// Santoyi DAR — the in-memory multitrack "tape".
//
// The tape is addressed spatially, in cells along its length (cellsPerInch is
// fixed when the tape is made), not in samples. That keeps the tape physical:
// audio recorded at 30 ips and played at 15 ips comes back at half speed, the
// way a real machine does.
//
// A full 5000 ft reel at 16 tracks would be gigabytes, so storage is sparse:
// a track only owns memory for stretches that were actually recorded. Memory
// chunks are handed to the audio thread through a lock-free single-producer /
// single-consumer pool, refilled from a non-audio thread (no allocation in the
// audio callback). Unrecorded tape reads back as digital silence: no hiss.
#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>

namespace santoyi
{

class TapeStore
{
public:
    TapeStore (int numTracks, int64_t totalCells, int chunkCells = 1 << 16, int poolCapacity = 1024);
    ~TapeStore();

    TapeStore (const TapeStore&) = delete;
    TapeStore& operator= (const TapeStore&) = delete;

    int numTracks() const noexcept       { return numTracks_; }
    int64_t totalCells() const noexcept  { return totalCells_; }

    // ---- audio thread ----
    // Sample at an integer cell (0 if never recorded).
    float readCell (int track, int64_t cell) const noexcept;
    // Linear interpolation at a fractional cell position.
    float readAt (int track, double cellPos) const noexcept;
    // Overwrite one cell (re-recording replaces what was there: no undo).
    bool writeCell (int track, int64_t cell, float value) noexcept;
    // The record head moved from cellFrom (sample x0) to cellTo (sample x1):
    // write every integer cell c with cellFrom < c <= cellTo, linearly
    // interpolated. At 1 cell per sample this is an exact copy of the input.
    void writeSpan (int track, double cellFrom, float x0, double cellTo, float x1) noexcept;

    // Number of writes dropped because the pool ran dry (should stay 0).
    uint64_t droppedWrites() const noexcept { return dropped_.load (std::memory_order_relaxed); }

    // ---- non-audio thread ----
    // Top up the spare-chunk pool to `target` chunks. Returns chunks added.
    int refillPool (int target);
    int chunksInUse() const noexcept { return inUse_.load (std::memory_order_relaxed); }
    int chunkCells() const noexcept { return chunkCells_; }

private:
    float* takeChunkFromPool() noexcept;
    float* chunkFor (int track, int64_t cell, bool create) const noexcept;

    const int numTracks_;
    const int64_t totalCells_;
    const int chunkCells_;
    const int64_t chunksPerTrack_;

    // chunk table: [track * chunksPerTrack + index]
    std::unique_ptr<std::atomic<float*>[]> table_;

    // SPSC ring of spare chunks
    std::vector<float*> ring_;
    std::atomic<size_t> head_ { 0 }; // consumer index
    std::atomic<size_t> tail_ { 0 }; // producer index

    std::mutex ownedLock_;
    std::vector<std::unique_ptr<float[]>> owned_;
    std::atomic<uint64_t> dropped_ { 0 };
    std::atomic<int> inUse_ { 0 };
};

} // namespace santoyi
