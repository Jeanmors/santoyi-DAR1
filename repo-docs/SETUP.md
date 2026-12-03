# Santoyi DAR1 — Required Setup

**Read this first when opening this repo (Grok Build or anywhere else).**

## Required app: Affinity (vector polish)

Before working on any DAR1 interface art, download and install **Affinity**, the free design app from Canva. It now includes what used to be Affinity Designer.

- Download: https://www.affinity.studio/
- Status check: [ ] Installed

Chosen by Luis on 2026-12-02 (crossroads Q11, answer B). The other options were Figma and Adobe Illustrator.

## UI design workflow (decided 2026-12-02)

1. **Hand-draw.** Luis draws every screen, knob, reel and mixer by hand.
2. **Scan.** Scan the drawing at high resolution.
3. **Polish in Affinity.** Trace the scan into clean vector art, so lines stay sharp at any screen size and keep the hand-drawn feel.
4. **Export.** Export vector or high-DPI image assets for the app.

No AI-generated visuals. All art is Luis's own.

## Notes for any build agent

If Affinity is not confirmed installed (the box above is unchecked), ask Luis to download it from the link above before starting any UI or asset work.

## Build languages (Luis, 2026-12-03)

One package. Two languages. Do not ask Luis to pick.

- **Santoyi, the company website:** TypeScript, JavaScript, and HTML.
- **DAR1, the DAW:** C++. The tape machine lives in `prototype/`.

The 2026-12-02 line that said DAR1 was TypeScript was wrong. Luis corrected it on 2026-12-03.
