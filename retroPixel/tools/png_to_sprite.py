#!/usr/bin/env python3
"""
png_to_sprite.py
--------------------------------------------------------
Pixel-art PNG dosyalarini PixelHeart projesinin Sprite/Animation
formatina (PROGMEM C header) cevirir. Boylece kendi tasarladigin
karakterleri/animasyonlari Aseprite, Piskel, GIMP gibi araclarla
cizip dogrudan firmware'e ekleyebilirsin.

Kullanim (tek sprite):
    python png_to_sprite.py goz_mutlu.png --name EYE_WINK --out eye_wink.h

Kullanim (animasyon - birden fazla frame, AYNI boyutta PNG'ler):
    python png_to_sprite.py frames/dans_0.png frames/dans_1.png frames/dans_2.png \
        --name ANIM_DANS --out anim_dans.h --frame-ms 150

Notlar:
  - PNG'ler SEFFAF arka planli olmali (alpha < 128 olan pikseller index 0
    = seffaf kabul edilir, ekranda hic cizilmez).
  - PALETTE_RGB listesi asagida, display_driver.cpp icindeki PALETTE_RGB
    tablosu ile BIREBIR AYNI SIRADA olmali. Yeni bir renk eklersen HER
    IKI YERE de eklemen gerekir.
  - Uretilen .h dosyasini projeye kopyala, PixelHeart.ino (veya istedigin
    baska bir .cpp) icinde #include et, frame_player ile oynat.
"""
import argparse
import sys
from pathlib import Path

try:
    from PIL import Image
except ImportError:
    sys.exit("Bu script icin Pillow gerekli -> pip install pillow")

# display_driver.cpp icindeki PALETTE_RGB ile BIREBIR AYNI SIRADA olmali!
PALETTE_RGB = [
    (0, 0, 0),        # 0 -> kullanilmiyor (seffaf kabul edilir)
    (139, 0, 0),      # 1 -> koyu kirmizi
    (220, 20, 60),    # 2 -> kirmizi
    (255, 182, 193),  # 3 -> acik pembe / highlight
    (255, 255, 255),  # 4 -> beyaz
    (30, 30, 30),     # 5 -> siyah / koyu gri (pupil vs.)
    (100, 200, 255),  # 6 -> mavi (robot goz halkasi)
    (255, 215, 0),    # 7 -> sari (uyari / surpriz ifadesi)
]


def closest_index(rgb):
    r, g, b = rgb[:3]
    best, best_dist = 0, float("inf")
    for i, (pr, pg, pb) in enumerate(PALETTE_RGB):
        if i == 0:
            continue  # 0 sadece seffaflik icin, renk eslestirmede kullanilmaz
        d = (r - pr) ** 2 + (g - pg) ** 2 + (b - pb) ** 2
        if d < best_dist:
            best, best_dist = i, d
    return best


def convert(path: Path):
    img = Image.open(path).convert("RGBA")
    w, h = img.size
    px = img.load()
    data = []
    for y in range(h):
        for x in range(w):
            r, g, b, a = px[x, y]
            data.append(0 if a < 128 else closest_index((r, g, b)))
    return w, h, data


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("pngs", nargs="+", help="frame_00.png frame_01.png ... (tek sprite icin sadece bir dosya)")
    ap.add_argument("--name", required=True, help="ornek: ANIM_DANS veya EYE_WINK")
    ap.add_argument("--out", required=True, help="cikis .h dosyasi")
    ap.add_argument("--frame-ms", type=int, default=120, help="animasyon ise frame suresi (ms)")
    ap.add_argument("--no-loop", action="store_true", help="animasyonu sadece bir kez oynat (varsayilan: loop)")
    args = ap.parse_args()

    frames = [convert(Path(p)) for p in args.pngs]
    w0, h0 = frames[0][0], frames[0][1]
    for w, h, _ in frames:
        if (w, h) != (w0, h0):
            sys.exit("Hata: verdigin tum PNG'ler AYNI boyutta olmali!")

    is_single = len(frames) == 1
    lines = [f"// Otomatik uretildi: png_to_sprite.py  ({len(frames)} frame, {w0}x{h0})\n\n"]

    for i, (w, h, data) in enumerate(frames):
        arr = ", ".join(str(v) for v in data)
        lines.append(f"static const uint8_t {args.name}_F{i}_DATA[{w * h}] PROGMEM = {{{arr}}};\n")

    if is_single:
        lines.append(f"\nconst Sprite {args.name} = {{ {w0}, {h0}, {args.name}_F0_DATA }};\n")
    else:
        lines.append(f"\nstatic const Sprite {args.name}_FRAMES[] = {{\n")
        for i in range(len(frames)):
            lines.append(f"  {{ {w0}, {h0}, {args.name}_F{i}_DATA }},\n")
        lines.append("};\n\n")
        lines.append(
            f"const Animation {args.name} = {{ {args.name}_FRAMES, {len(frames)}, "
            f"{args.frame_ms}, {'false' if args.no_loop else 'true'}, /*scale=*/10 }};\n"
        )
        lines.append("// NOT: scale degerini kendi sprite boyutuna gore config.h'deki ekran\n")
        lines.append("// olculerine bakarak ayarla (orn. EYE_SCALE / HEART_SCALE gibi).\n")

    Path(args.out).write_text("".join(lines), encoding="utf-8")
    print(f"Yazildi: {args.out}  ({len(frames)} frame, {w0}x{h0})")


if __name__ == "__main__":
    main()
