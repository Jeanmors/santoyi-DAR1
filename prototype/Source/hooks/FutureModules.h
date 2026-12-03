// Santoyi DAR — hooks for parts that are NOT in this prototype.
// Interfaces only; no implementations. Each one is a place Luis's own designs
// plug in later (see /workspace/santoyi-dar/notes.md).
#pragma once

namespace santoyi
{

// TODO(tube-stage / preamp): circuit model built by Luis from archival
// schematics (real-time solution of the tube stage's circuit equations).
// TODO(LA-2A): exactly ONE compressor, Luis's own model from schematics.
// Both would implement this per-channel processor interface.
struct ChannelProcessor
{
    virtual ~ChannelProcessor() = default;
    virtual void prepare (double sampleRate, int maxBlock) = 0;
    virtual void process (float* samples, int numSamples) noexcept = 0;
};

// TODO(mixer): Soundcraft-style 16-channel mixer, original design drawn by Luis.
struct MixerHook
{
    virtual ~MixerHook() = default;
    virtual void mixTrackOutputs (const float* const* trackOutputs, int numTracks,
                                  float* const* deviceOutputs, int numOutputs, int numSamples) noexcept = 0;
};

// TODO(splice-edit): tape-splicing edit mode, the ONLY editing allowed.
// Select a reel, enter edit mode, razor blade + splicing tape; the waveform is
// ONLY ever visible in this view. Not implemented; the transport refuses
// nothing on its behalf yet.
struct SpliceEditHook
{
    virtual ~SpliceEditHook() = default;
    virtual bool canEnterEditMode() const = 0;
};

// TODO(plugins): VST3 / VST2 hosting via JUCE (hardware-emulation plugins).

// TODO(repro-head-offset): the playback (repro) head sits a little after the
// record/sync head. This prototype plays back from the sync position
// (zero offset), the way sync/overdub monitoring works.

} // namespace santoyi
