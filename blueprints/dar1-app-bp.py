#!/usr/bin/env python3
"""Blueprint wireframes of the Santoyi DAR1 DAW app.
Boxes, circles, and minimal structural lines only.
Drawn only from items Luis specified in notes.md.
"""
import os
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle, FancyBboxPatch, Polygon, Arc, PathPatch
from matplotlib.path import Path

BG = "#1f4e8c"
W = "white"
OUT = "/workspace/santoyi-dar/blueprints"
FONT = "DejaVu Sans Mono"
LW = 1.25
TOTAL = 7


def new_fig():
    fig, ax = plt.subplots(figsize=(16, 10), facecolor=BG, dpi=100)
    ax.set_facecolor(BG)
    ax.set_xlim(0, 160)
    ax.set_ylim(0, 100)
    ax.set_aspect("equal")
    ax.axis("off")
    fig.subplots_adjust(left=0, right=1, top=1, bottom=0)
    ax.set_position([0, 0, 1, 1])
    return fig, ax


def box(ax, x, y, w, h, ls="-", lw=LW):
    ax.add_patch(Rectangle((x, y), w, h, fill=False, ec=W, lw=lw, ls=ls))


def circ(ax, x, y, r, lw=LW):
    ax.add_patch(Circle((x, y), r, fill=False, ec=W, lw=lw))


def txt(ax, x, y, s, fs=9, ha="left", va="center", **kw):
    ax.text(
        x, y, s, color=W, ha=ha, va=va, fontsize=fs,
        fontfamily=FONT, linespacing=1.35, **kw,
    )


def boxt(ax, x, y, w, h, s, fs=9, ls="-", lw=LW, va="center"):
    box(ax, x, y, w, h, ls=ls, lw=lw)
    txt(ax, x + w / 2, y + h / 2, s, fs=fs, ha="center", va=va)


def title(ax, n, name):
    txt(ax, 80, 96.8, f"{n} / {TOTAL}  DAR1: {name}", fs=16, ha="center", va="center")
    box(ax, 3, 3, 154, 90.5, lw=1.4)


def save(fig, name):
    path = os.path.join(OUT, name)
    fig.savefig(path, dpi=100, facecolor=BG, pad_inches=0)
    plt.close(fig)
    print(path)


# ---------------------------------------------------------------------------
# 1 / 7  Main window
# ---------------------------------------------------------------------------
def screen_main():
    fig, ax = new_fig()
    title(ax, 1, "Main window")

    # menu bar
    box(ax, 5, 86.2, 150, 6.2)
    boxt(ax, 6.2, 87.0, 16, 4.6, "File", fs=11)
    boxt(ax, 23.4, 87.0, 16, 4.6, "Edit", fs=11)
    boxt(ax, 40.6, 87.0, 36, 4.6, "Degrade: on/off", fs=11)
    circ(ax, 80.0, 89.3, 1.7)
    txt(ax, 80.0, 89.3, "i", fs=9, ha="center", va="center")
    txt(ax, 83.0, 89.3, "info", fs=8, ha="left", va="center")
    txt(
        ax, 5.5, 84.6,
        "Degrade toggle is in the File or Edit menu (notes).",
        fs=7, ha="left", va="center",
    )

    # reels + head
    circ(ax, 28, 70.5, 11.2)
    txt(ax, 28, 70.5, "reel", fs=11, ha="center")
    circ(ax, 76, 70.5, 11.2)
    txt(ax, 76, 70.5, "reel", fs=11, ha="center")
    ax.plot([39.2, 64.5], [70.5, 70.5], color=W, lw=LW)
    boxt(ax, 47.5, 67.4, 17, 6.2, "tape head", fs=10)
    txt(ax, 52, 57.8, "reels degrade along with the head", fs=8, ha="center")

    # degrade info callout (exact idea from notes, with a smiley)
    box(ax, 92, 62.5, 61, 22.5, ls="--")
    txt(ax, 122.5, 82.0, "info button", fs=8, ha="center")
    txt(
        ax, 94.0, 71.8,
        "the tape head degrades with use, and\n"
        "each reel degrades too; STOCK MODE\n"
        "has no degrading; some users want\n"
        "the degraded sound.  :)",
        fs=9, ha="left", va="center",
    )

    # controls
    boxt(ax, 5, 48.0, 42, 8.0, "transport:\nnot decided yet", fs=9)
    box(ax, 48.5, 48.0, 106.5, 8.0)
    txt(ax, 50.5, 54.0, "tape size", fs=8, ha="left", va="center")
    sizes = ["cassette", '1/8"', '1/4"', '1/2"', '1"', '2"']
    for i, s in enumerate(sizes):
        boxt(ax, 50.5 + i * 13.2, 48.6, 12.5, 3.8, s, fs=8)
    txt(ax, 131.5, 54.0, "16 files per tape", fs=8, ha="left", va="center")

    boxt(
        ax, 5, 40.4, 74, 7.0,
        "pitch  (range per reel:\nsmall MT-8X-style  +/-12%   or   big pro-deck  +/-50%)",
        fs=8,
    )
    boxt(ax, 80.5, 40.4, 74.5, 7.0, "lo-fi warp\nintensity only  (user-adjustable)", fs=9)

    # 16-channel mixer strip (layout boxes only)
    txt(ax, 80, 38.2, "16-channel mixer  (hand-drawn by Luis)", fs=9, ha="center")
    for i in range(16):
        x = 5 + i * 9.375
        box(ax, x, 21.2, 8.7, 13.2)
        txt(ax, x + 4.35, 22.6, str(i + 1), fs=8, ha="center")

    # bottom: one compressor + wifi indicator (exact wording)
    boxt(ax, 5, 5.0, 32, 15.5, "SF-1A\n(one compressor)", fs=10)
    box(ax, 38.5, 5.0, 116.5, 15.5)
    txt(ax, 40.5, 18.4, "Wi-Fi / offline persistent indicator", fs=8, ha="left")
    txt(
        ax, 40.5, 11.4,
        "Warning: data is saved on your computer. You are not logged into\n"
        "Wi-Fi. Do you want to log into your account and save this? Moving\n"
        "forward, everything you save can be on your website account at\n"
        "santoyi.com/DAR1.",
        fs=8, ha="left", va="center",
    )

    save(fig, "dar1-bp-01-main.png")


# ---------------------------------------------------------------------------
# 2 / 7  Mixer
# ---------------------------------------------------------------------------
def screen_mixer():
    fig, ax = new_fig()
    title(ax, 2, "Mixer")

    txt(ax, 80, 88.8, "Soundcraft-style 16-channel mixer", fs=13, ha="center")
    txt(
        ax, 80, 85.4,
        "original graphic design, hand-drawn by Luis   |   layout boxes only",
        fs=9, ha="center",
    )

    # 16 empty channel strips
    left, right, top, bot = 6.0, 154.0, 82.5, 14.5
    gap = 0.6
    n = 16
    cw = (right - left - gap * (n - 1)) / n
    for i in range(n):
        x = left + i * (cw + gap)
        box(ax, x, bot, cw, top - bot)
        txt(ax, x + cw / 2, top - 3.2, str(i + 1), fs=12, ha="center")
        # empty interior — no invented faders/knobs
        box(ax, x + 1.1, bot + 3.5, cw - 2.2, top - bot - 9.0, ls="--")
        txt(ax, x + cw / 2, bot + 1.7, "", fs=7, ha="center")

    box(ax, 6.0, 5.0, 148.0, 8.0)
    txt(
        ax, 80, 9.0,
        "channel strip controls: not decided yet     |     master section: not decided yet\n"
        "2D hand-drawn (pencil and paint), not 3D rotatable.  Luis will draw this himself.",
        fs=9, ha="center", va="center",
    )

    save(fig, "dar1-bp-02-mixer.png")


# ---------------------------------------------------------------------------
# 3 / 7  Tape splice edit mode
# ---------------------------------------------------------------------------
def screen_splice():
    fig, ax = new_fig()
    title(ax, 3, "Tape splice edit mode")

    txt(ax, 6, 89.5, "the only editing   |   select a reel, enter edit mode", fs=9, ha="left")

    # educational box, top right, with exit — kept clear of the tape strip
    box(ax, 96, 71.5, 59, 19.8)
    txt(ax, 98, 88.6, "educational box", fs=8, ha="left")
    boxt(ax, 140.5, 86.8, 12.5, 3.4, "exit", fs=8)
    txt(
        ax, 98.0, 79.4,
        "In the 60s, production was done\n"
        "manually. This is a clear example\n"
        "of how editing a record — slicing,\n"
        "comping vocals and full tracks —\n"
        "was done.",
        fs=8, ha="left", va="center",
    )
    txt(ax, 125.5, 73.0, "(fades or can be exited)", fs=7, ha="center")

    # reel out on screen
    circ(ax, 28, 58.0, 15.5)
    circ(ax, 28, 58.0, 3.0)  # hub, structural
    txt(ax, 28, 38.8, "reel out on screen\n(can rotate)", fs=9, ha="center")

    # tape stretched across, completely below the educational box
    box(ax, 48, 48.5, 105, 18.5)
    txt(ax, 50, 64.2, "virtual tape stretched out across the screen", fs=8, ha="left")
    xs = np.linspace(52, 149, 80)
    ys = 58.0 + 3.6 * np.sin((xs - 52) / 6.2) * np.exp(-0.002 * (xs - 95) ** 2)
    ax.plot(xs, ys, color=W, lw=1.15)
    txt(ax, 100.5, 51.0, "waveform  (only visible in this view)", fs=8, ha="center")

    # razor blade tool — unfilled geometry + label
    blade = np.array([18.0, 24.0, 18.0, 18.0])
    # handle rect + triangle blade, laid horizontally
    box(ax, 10, 22.0, 18, 5.5)
    tri = Polygon(
        [(28.0, 22.0), (40.0, 24.75), (28.0, 27.5)],
        closed=True, fill=False, ec=W, lw=LW,
    )
    ax.add_patch(tri)
    txt(ax, 24, 19.2, "razor blade tool", fs=9, ha="center")

    # blue splicing tape — a rectangle only, color named in the label
    box(ax, 50, 20.0, 36, 10.0)
    txt(ax, 68, 25.0, "blue splicing tape", fs=10, ha="center")

    # leftover empty area: anything else not decided
    boxt(ax, 92, 14.5, 61, 15.5, "other splice-kit layout:\nnot decided yet", fs=9)

    txt(
        ax, 80, 8.5,
        "no digital cut-and-paste, no drag-and-drop regions   |   waveform is only visible here",
        fs=8, ha="center",
    )

    save(fig, "dar1-bp-03-splice.png")


# ---------------------------------------------------------------------------
# 4 / 7  File menu and save
# ---------------------------------------------------------------------------
def screen_file():
    fig, ax = new_fig()
    title(ax, 4, "File menu and save")

    # leftover menu bar fragment
    box(ax, 5, 85.5, 42, 6.0)
    boxt(ax, 6.0, 86.2, 16, 4.6, "File", fs=11)
    boxt(ax, 23.0, 86.2, 16, 4.6, "Edit", fs=11)

    # File dropdown with named items only
    box(ax, 5, 36.0, 52, 49.5)
    txt(ax, 31, 83.0, "File", fs=10, ha="center")
    items = [
        "Save DAR 1 Set",
        "Open New DAR 1 Set",
        "Open Recent",
        "Export audio",
        "Save to online account",
    ]
    for i, item in enumerate(items):
        boxt(ax, 7, 73.8 - i * 6.4, 48, 5.5, item, fs=10)
    box(ax, 7, 37.5, 48, 9.0, ls="--")
    txt(
        ax, 31, 42.0,
        "other File menu items:\nnot decided yet",
        fs=8, ha="center",
    )

    txt(
        ax, 5, 33.0,
        "mirrors Ableton Live's File menu structure;\n"
        "every \"Live\" is replaced by \"DAR 1\".",
        fs=8, ha="left", va="top",
    )

    # sequence label
    txt(ax, 108, 90.0, "when the user hits SAVE, two questions in sequence", fs=8, ha="center")

    # Save dialog 1
    box(ax, 61, 64.0, 94, 24.5)
    txt(ax, 63, 85.8, "1.", fs=11, ha="left")
    txt(
        ax, 68, 82.5,
        "Would you like to save these files on your computer,\n"
        "on your online account, or both?",
        fs=9, ha="left", va="center",
    )
    boxt(ax, 64, 66.0, 27.5, 8.0, "A)\ncomputer only", fs=8)
    boxt(ax, 94, 66.0, 27.5, 8.0, "B)\nonline account only", fs=8)
    boxt(ax, 124, 66.0, 27.5, 8.0, "C)\nboth", fs=8)

    # Save dialog 2
    box(ax, 61, 42.0, 94, 20.0)
    txt(ax, 63, 59.2, "2.", fs=11, ha="left")
    txt(
        ax, 68, 55.8,
        "Would you like to update both of these files on your\n"
        "computer and online, or only online?",
        fs=9, ha="left", va="center",
    )
    # options are in the question itself; do not invent extra buttons
    boxt(ax, 64, 44.0, 43, 6.0, "update both", fs=8)
    boxt(ax, 110, 44.0, 41, 6.0, "only online", fs=8)

    # Login box
    box(ax, 61, 16.5, 94, 23.0)
    txt(ax, 63, 36.8, "Save to online account, if not logged in:", fs=8, ha="left")
    boxt(ax, 64, 29.5, 88, 5.5, "Log in to Santoyi DAR.", fs=12)
    boxt(ax, 64, 18.5, 88, 9.5, "login fields: not decided yet", fs=9)

    txt(
        ax, 80, 9.5,
        "Save keeps the project exactly where it is — nothing moves or resets.\n"
        "Only New DAR Set starts a fresh project.   Example project name: Charlie's Dreams.",
        fs=8, ha="center",
    )

    save(fig, "dar1-bp-04-file-save.png")


# ---------------------------------------------------------------------------
# 5 / 7  Degrade / demagnetizer
# ---------------------------------------------------------------------------
def screen_degrade():
    fig, ax = new_fig()
    title(ax, 5, "Degrade / demagnetizer")

    # zoomed tape head (circle kept clear of the head box below it)
    box(ax, 8, 40.0, 70, 48.0)
    txt(ax, 43, 85.0, "tape head  (zooms out)", fs=11, ha="center")
    circ(ax, 43, 66.5, 12.0)
    box(ax, 29, 45.5, 28, 7.0)
    txt(ax, 43, 49.0, "head", fs=10, ha="center")
    txt(ax, 43, 42.4, "reels on screen degrade along with the head", fs=8, ha="center")

    # small reels still present
    circ(ax, 20, 76.0, 6.0)
    txt(ax, 20, 76.0, "reel", fs=8, ha="center")
    circ(ax, 66, 76.0, 6.0)
    txt(ax, 66, 76.0, "reel", fs=8, ha="center")

    # notification
    box(ax, 82, 62.0, 70, 26.0)
    txt(ax, 117, 84.0, "notification", fs=8, ha="center")
    txt(ax, 117, 76.5, "Tape head degrading, replace?", fs=13, ha="center")
    txt(ax, 117, 70.0, "FREE replacement", fs=11, ha="center")
    boxt(ax, 90, 64.0, 54, 4.5, "response controls: not decided yet", fs=8)

    # demagnetizer tool — handle rect + curved tip + plug, white lines only
    box(ax, 82, 16.5, 70, 42.0)
    txt(ax, 117, 55.5, "demagnetizer tool", fs=11, ha="center")
    # black handle (named in label; drawn as a rectangle)
    box(ax, 96, 36.0, 10, 14.0, lw=1.6)
    txt(ax, 101, 43.0, "handle", fs=7, ha="center")
    # red curved tip (named in label; drawn as an arc + short stem)
    ax.plot([106, 118], [43.0, 43.0], color=W, lw=1.6)
    ax.add_patch(Arc((118, 47.5), 9, 9, theta1=-90, theta2=90, ec=W, lw=1.6))
    txt(ax, 124, 47.5, "curved tip", fs=8, ha="left")
    # plug in
    box(ax, 98, 30.5, 6, 5.5)
    ax.plot([101, 101], [30.5, 26.5], color=W, lw=LW)
    ax.plot([99, 99], [26.5, 23.5], color=W, lw=LW)
    ax.plot([103, 103], [26.5, 23.5], color=W, lw=LW)
    txt(ax, 117, 27.0, "plug in", fs=9, ha="center")
    txt(
        ax, 117, 20.0,
        "red curved tip, black handle\n(colors named, not painted here)",
        fs=8, ha="center",
    )

    txt(
        ax, 80, 9.5,
        "STOCK MODE has no degrading.   Degrade: on/off, with info button.",
        fs=9, ha="center",
    )

    save(fig, "dar1-bp-05-degrade.png")


# ---------------------------------------------------------------------------
# 6 / 7  Phone app
# ---------------------------------------------------------------------------
def screen_phone():
    fig, ax = new_fig()
    title(ax, 6, "Phone app")

    # phone outline (bottom raised so the page footer stays outside)
    box(ax, 7, 13.0, 46, 78.0, lw=1.6)
    txt(ax, 30, 87.5, "phone", fs=8, ha="center")
    txt(ax, 30, 83.5, "Charlie's Dreams", fs=10, ha="center")
    box(ax, 10, 72.5, 40, 8.5)
    txt(ax, 30, 76.75, "full DAW  and  controller\n(same time)", fs=8, ha="center")

    # compact 16-channel mixer boxes
    txt(ax, 30, 70.6, "16-channel mixer  (hand-drawn by Luis)", fs=7, ha="center")
    for i in range(8):
        x = 10 + i * 5.0
        box(ax, x, 58.5, 4.6, 10.5)
        txt(ax, x + 2.3, 59.7, str(i + 1), fs=6, ha="center")
    for i in range(8):
        x = 10 + i * 5.0
        box(ax, x, 47.0, 4.6, 10.5)
        txt(ax, x + 2.3, 48.2, str(i + 9), fs=6, ha="center")

    boxt(ax, 10, 40.5, 40, 5.0, "Export audio", fs=10)

    txt(ax, 30, 38.4, "destinations", fs=7, ha="center")
    boxt(ax, 10, 32.0, 40, 5.0, "AudioShare", fs=9)
    boxt(ax, 10, 26.2, 40, 5.0, "Dropbox", fs=9)
    boxt(ax, 10, 20.4, 40, 5.0, "Google Drive", fs=9)

    txt(
        ax, 30, 16.2,
        "native share menu\n24-bit cap (platform limit)",
        fs=7, ha="center",
    )

    # right-side specified dialogs / notes — not invented chrome
    box(ax, 58, 66.0, 96, 25.5)
    txt(ax, 60, 88.5, "exact on-screen question  (for each destination)", fs=8, ha="left")
    txt(
        ax, 106, 80.5,
        "Would you like Santoyi DAR 1 to save your\n"
        "[service] login information?",
        fs=11, ha="center", va="center",
    )
    txt(ax, 106, 73.4, "[service]  =  Dropbox, AudioShare, or Google Drive", fs=8, ha="center")
    boxt(ax, 70, 67.5, 32, 4.2, "YES", fs=10)
    boxt(ax, 110, 67.5, 32, 4.2, "NO", fs=10)

    box(ax, 58, 48.5, 96, 15.5)
    txt(
        ax, 106, 56.2,
        "YES: the app stays logged in and future exports send automatically.\n"
        "NO: the user must log in manually every time they export to that service.",
        fs=9, ha="center", va="center",
    )

    box(ax, 58, 16.5, 96, 29.5)
    txt(ax, 60, 43.2, "as specified", fs=8, ha="left")
    txt(
        ax, 60, 29.8,
        "The mobile app is itself a full DAW and a controller for the\n"
        "desktop app simultaneously. Whatever moves on the phone moves\n"
        "on the computer and vice versa.\n"
        "\n"
        "When logged into the same Wi-Fi, the phone app and desktop app\n"
        "control each other and mirror each other.\n"
        "\n"
        "One singular project file (e.g. Charlie's Dreams).  Raw recordings\n"
        "stay on each device; only mix settings travel.\n"
        "\n"
        "Phone version is not a demo.  Recording happens on the computer.",
        fs=8, ha="left", va="center",
    )

    txt(
        ax, 80, 7.5,
        "website or mobile app   |   same yes/no question for each of the three destinations",
        fs=8, ha="center",
    )

    save(fig, "dar1-bp-06-phone.png")


# ---------------------------------------------------------------------------
# 7 / 7  SF-1A plugin window
# ---------------------------------------------------------------------------
def screen_sf1a():
    fig, ax = new_fig()
    title(ax, 7, "SF-1A")

    # plugin window frame
    box(ax, 18, 18.0, 124, 68.0, lw=1.5)
    boxt(ax, 22, 76.0, 44, 7.0, "SANTOYI SF-1A", fs=13)

    # face artwork reserved for Luis — empty box, no generated art
    box(ax, 22, 34.0, 116, 38.5, ls="--")
    txt(ax, 80, 57.0, "face artwork: hand-drawn by Luis", fs=13, ha="center")
    txt(
        ax, 80, 48.0,
        "not drawn here\n"
        "look reference (for Luis's drawing only):\n"
        "ProCo RAT, black metal, white letters",
        fs=9, ha="center",
    )

    boxt(ax, 22, 22.0, 116, 9.5, "controls: not decided yet", fs=12)

    txt(
        ax, 80, 11.5,
        "exactly one compressor in the DAW   |   a Santoyi edition / hybrid of the dbx 165 and the LA-2A",
        fs=8, ha="center",
    )

    save(fig, "dar1-bp-07-sf1a.png")


if __name__ == "__main__":
    screen_main()
    screen_mixer()
    screen_splice()
    screen_file()
    screen_degrade()
    screen_phone()
    screen_sf1a()
