#!/usr/bin/env python3
"""Render crisp, nearest-neighbor-scaled File/Edit menu font samples.
No antialiasing. Dry black, gray, and white only.
"""

from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path("/workspace/santoyi-dar/font-samples")
BASE_W, BASE_H = 300, 125
SCALE = 4  # 1200 x 500
NATIVE = 16

WHITE = (255, 255, 255)
LIGHT = (232, 232, 232)
MID = (90, 90, 90)
NEAR_BLACK = (17, 17, 17)

MENU_ITEMS = [
    "Save DAR 1 Set",
    "Open New DAR 1 Set",
    "Open Recent",
    "Export audio",
]

FONTS = [
    {
        "name": "Pixel Operator",
        "path": ROOT / "fonts/extracted/pixel-operator/PixelOperator.ttf",
        "out": ROOT / "pixel-operator.png",
    },
    {
        "name": "Kenney Pixel",
        "path": ROOT / "fonts/extracted/kenney/Fonts/Kenney Pixel.ttf",
        "out": ROOT / "kenney-pixel.png",
    },
    {
        "name": "m5x7",
        "path": ROOT / "fonts/m5x7.ttf",
        "out": ROOT / "m5x7.png",
    },
    {
        "name": "monogram",
        "path": ROOT / "fonts/monogram.ttf",
        "out": ROOT / "monogram.png",
    },
]


def text_size(font, text):
    bbox = font.getbbox(text)
    return bbox[2] - bbox[0], bbox[3] - bbox[1]


def text_draw(draw, xy, text, font, fill):
    # Anchor on integer pixels; fontmode "1" is set on draw.
    draw.text(xy, text, font=font, fill=fill)


def render_one(spec):
    font = ImageFont.truetype(str(spec["path"]), size=NATIVE)
    img = Image.new("RGB", (BASE_W, BASE_H), WHITE)
    draw = ImageDraw.Draw(img)
    draw.fontmode = "1"

    # Font name label
    label_x, label_y = 12, 8
    text_draw(draw, (label_x, label_y), spec["name"], font, NEAR_BLACK)

    # Menu bar
    bar_x = 12
    bar_y = 32
    bar_h = 18
    bar_w = BASE_W - 24
    draw.rectangle([bar_x, bar_y, bar_x + bar_w - 1, bar_y + bar_h - 1], fill=LIGHT, outline=NEAR_BLACK)

    file_text = "File"
    edit_text = "Edit"
    fw, fh = text_size(font, file_text)
    ew, eh = text_size(font, edit_text)
    gap = 12  # visual gap matching "File   Edit"

    file_box_x0 = bar_x + 1
    file_box_y0 = bar_y + 1
    file_box_x1 = file_box_x0 + fw + 8
    file_box_y1 = bar_y + bar_h - 2
    # Open File item: invert
    draw.rectangle([file_box_x0, file_box_y0, file_box_x1, file_box_y1], fill=NEAR_BLACK)

    # Vertically center text in the bar using the font bbox
    file_bbox = font.getbbox(file_text)
    text_h = file_bbox[3] - file_bbox[1]
    text_y = bar_y + (bar_h - text_h) // 2 - file_bbox[1]
    file_tx = file_box_x0 + 4
    text_draw(draw, (file_tx, text_y), file_text, font, WHITE)

    edit_tx = file_box_x1 + gap
    text_draw(draw, (edit_tx, text_y), edit_text, font, NEAR_BLACK)

    # Dropdown under File
    item_heights = []
    item_widths = []
    for item in MENU_ITEMS:
        iw, ih = text_size(font, item)
        item_widths.append(iw)
        item_heights.append(ih)
    row_h = max(item_heights) + 6
    inner_pad = 6
    drop_w = max(item_widths) + inner_pad * 2
    drop_h = row_h * len(MENU_ITEMS) + 2
    drop_x = file_box_x0
    drop_y = bar_y + bar_h - 1  # overlap the bar edge by 1px so it reads as attached
    # Keep on canvas
    if drop_x + drop_w >= BASE_W - 12:
        drop_w = BASE_W - 12 - drop_x
    if drop_y + drop_h >= BASE_H - 6:
        # should still fit; shrink row if ever needed
        pass

    draw.rectangle(
        [drop_x, drop_y, drop_x + drop_w - 1, drop_y + drop_h - 1],
        fill=WHITE,
        outline=NEAR_BLACK,
    )

    for i, item in enumerate(MENU_ITEMS):
        iy = drop_y + 1 + i * row_h
        # center-ish vertically in the row
        ib = font.getbbox(item)
        ty = iy + (row_h - (ib[3] - ib[1])) // 2 - ib[1]
        text_draw(draw, (drop_x + inner_pad, ty), item, font, NEAR_BLACK)

    out = img.resize((BASE_W * SCALE, BASE_H * SCALE), Image.Resampling.NEAREST)
    assert out.size == (1200, 500)
    out.save(spec["out"], "PNG")
    print(f"wrote {spec['out']} {out.size}")


def main():
    for spec in FONTS:
        render_one(spec)


if __name__ == "__main__":
    main()
