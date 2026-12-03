#include "core/TapeStore.h"

#include <algorithm>
#include <cmath>

namespace santoyi
{

TapeStore::TapeStore (int numTracks, int64_t totalCells, int chunkCells, int poolCapacity)
    : numTracks_ (numTracks),
      totalCells_ (totalCells),
      chunkCells_ (chunkCells),
      chunksPerTrack_ ((totalCells + chunkCells - 1) / chunkCells),
      table_ (new std::atomic<float*>[(size_t) (numTracks * ((totalCells + chunkCells - 1) / chunkCells))]),
      ring_ ((size_t) poolCapacity + 1, nullptr)
{
    const int64_t n = numTracks_ * chunksPerTrack_;
    for (int64_t i = 0; i < n; ++i)
        table_[(size_t) i].store (nullptr, std::memory_order_relaxed);
}

TapeStore::~TapeStore() = default;

float* TapeStore::chunkFor (int track, int64_t cell, bool create) const noexcept
{
    if (track < 0 || track >= numTracks_ || cell < 0 || cell >= totalCells_)
        return nullptr;

    auto& slot = table_[(size_t) (track * chunksPerTrack_ + cell / chunkCells_)];
    float* c = slot.load (std::memory_order_acquire);
    if (c == nullptr && create)
    {
        c = const_cast<TapeStore*> (this)->takeChunkFromPool();
        if (c != nullptr)
            slot.store (c, std::memory_order_release);
    }
    return c;
}

float TapeStore::readCell (int track, int64_t cell) const noexcept
{
    const float* c = chunkFor (track, cell, false);
    return c != nullptr ? c[cell % chunkCells_] : 0.0f;
}

float TapeStore::readAt (int track, double cellPos) const noexcept
{
    const double fl = std::floor (cellPos);
    const auto i = (int64_t) fl;
    const auto frac = (float) (cellPos - fl);
    const float a = readCell (track, i);
    if (frac == 0.0f)
        return a;
    const float b = readCell (track, i + 1);
    return a + (b - a) * frac;
}

bool TapeStore::writeCell (int track, int64_t cell, float value) noexcept
{
    float* c = chunkFor (track, cell, true);
    if (c == nullptr)
    {
        if (cell >= 0 && cell < totalCells_)
            dropped_.fetch_add (1, std::memory_order_relaxed);
        return false;
    }
    c[cell % chunkCells_] = value;
    return true;
}

void TapeStore::writeSpan (int track, double cellFrom, float x0, double cellTo, float x1) noexcept
{
    const double span = cellTo - cellFrom;
    if (span <= 0.0)
        return;
    const auto first = (int64_t) std::floor (cellFrom) + 1;
    const auto last  = (int64_t) std::floor (cellTo);
    for (int64_t c = first; c <= last; ++c)
    {
        const auto t = (float) (((double) c - cellFrom) / span);
        writeCell (track, c, t >= 1.0f ? x1 : x0 + (x1 - x0) * t);
    }
}

float* TapeStore::takeChunkFromPool() noexcept
{
    const size_t h = head_.load (std::memory_order_relaxed);
    if (h == tail_.load (std::memory_order_acquire))
        return nullptr; // empty
    float* c = ring_[h];
    head_.store ((h + 1) % ring_.size(), std::memory_order_release);
    inUse_.fetch_add (1, std::memory_order_relaxed);
    return c;
}

int TapeStore::refillPool (int target)
{
    int added = 0;
    for (;;)
    {
        const size_t t = tail_.load (std::memory_order_relaxed);
        const size_t h = head_.load (std::memory_order_acquire);
        const size_t count = (t + ring_.size() - h) % ring_.size();
        const size_t next = (t + 1) % ring_.size();
        if ((int) count >= target || next == h)
            break;

        auto chunk = std::make_unique<float[]> ((size_t) chunkCells_); // zero-filled = silence
        ring_[t] = chunk.get();
        {
            std::lock_guard<std::mutex> g (ownedLock_);
            owned_.push_back (std::move (chunk));
        }
        tail_.store (next, std::memory_order_release);
        ++added;
    }
    return added;
}

} // namespace santoyi
