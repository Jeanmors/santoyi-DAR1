# Santoyi DAR — How DAW and Plug-in Interfaces Get Designed (facts only)
_Standing addition (Luis said yes, 2026-12-02 6:19 PM): hand-drawn art scanned and traced to vector; Figma / Affinity / Illustrator workflows; 3D-rendered knobs and filmstrips; retina/high-DPI scaling. Dated findings with links. Facts only, no advice. No visual assets are generated here._

## 2026-12-03 — High-DPI scaling in two shipping DAWs
- **Reason 12** (Sound On Sound, Jan 2022): Reason Studios required high-resolution panel artwork from Rack Extension developers years before the app could display it; Reason 12's new graphics engine then rendered the Rack, Browser and Mixer at double resolution on retina/UHD/4K screens and made the whole app scalable independently of the OS. Users' main gap: no separate Rack zoom. https://www.soundonsound.com/reviews/reason-studios-reason-12
- **Pro Tools 2026.11** (Avid release notes, Nov 3, 2026): native High-DPI on Windows with per-monitor DPI awareness (windows adapt when moved between screens with different scaling); all Avid plug-ins made HiDPI-aware, plus a scaling option for third-party plug-ins. https://kb.avid.com/pkb/articles/en_US/Knowledge/Pro-Tools-2026-11-Release-Notes
- Fact pattern: both vendors treated "art drawn at 2× from the start" as the prerequisite and per-display scaling as the follow-up, years apart.
