import sys
import os
from PIL import Image

def rgb_to_rgb565(r, g, b):
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

def process_gif(gif_path, out_name):
    print(f"Processing {gif_path}...")
    img = Image.open(gif_path)
    frames = []
    
    # To handle transparency and disposal correctly, we composite over a black background.
    # PIL can be tricky with GIF frames, so we keep track of the accumulated frame.
    bg_color = (0, 0, 0, 255) # Black background
    canvas = Image.new('RGBA', img.size, bg_color)
    
    try:
        while True:
            # Paste the current frame onto the canvas (handles transparency)
            canvas.paste(img, (0, 0), img.convert('RGBA'))
            frames.append(canvas.convert('RGB'))
            img.seek(len(frames))
    except EOFError:
        pass

    w, h = frames[0].size
    total_h = h * len(frames)
    
    # Scale down if it's too large to fit in memory easily or on screen (320x240)
    # Let's cap dimensions to e.g. 160x160 max to save flash space if needed, 
    # but the user's GIFs are ~156x200, which is perfectly fine for 240x320 screen.
    # To save flash, if height > 160, let's scale it down by 50%?
    # Wait, 156*200 = 31200 bytes. 18 frames = 561KB. It fits! We don't MUST scale.
    # I'll leave native size for now.

    sprite_sheet = Image.new('RGB', (w, total_h))
    for i, frame in enumerate(frames):
        sprite_sheet.paste(frame, (0, i * h))
    
    print(f"Quantizing to 256 colors... (Frames: {len(frames)}, W:{w}, H:{h})")
    quantized = sprite_sheet.quantize(colors=255, method=Image.Quantize.FASTOCTREE)
    palette_rgb = quantized.getpalette()[:255*3]
    
    palette_565 = []
    for i in range(0, len(palette_rgb), 3):
        r, g, b = palette_rgb[i:i+3]
        palette_565.append(rgb_to_rgb565(r, g, b))
        
    frame_arrays = []
    for i in range(len(frames)):
        frame_q = quantized.crop((0, i * h, w, (i+1) * h))
        data = list(frame_q.getdata())
        frame_arrays.append(data)
        
    out_h = f"{out_name}.h"
    var_name = out_name.upper()
    print(f"Writing C++ header to {out_h}...")
    with open(out_h, 'w') as f:
        f.write(f"#ifndef {var_name}_H\n#define {var_name}_H\n\n")
        f.write("#include <Arduino.h>\n")
        f.write("#include \"frame_player.h\"\n\n")
        f.write(f"const uint16_t {var_name}_PALETTE[{len(palette_565)}] PROGMEM = {{\n")
        for i, c in enumerate(palette_565):
            f.write(f"0x{c:04X},")
            if (i+1) % 16 == 0: f.write("\n")
        f.write("\n};\n\n")
        
        for i, data in enumerate(frame_arrays):
            f.write(f"const uint8_t {var_name}_FRAME_{i}[{w * h}] PROGMEM = {{\n")
            for j, val in enumerate(data):
                f.write(f"{val},")
                if (j+1) % 32 == 0: f.write("\n")
            f.write("\n};\n\n")
            
        f.write(f"const uint8_t* const {var_name}_FRAMES[{len(frames)}] PROGMEM = {{\n")
        for i in range(len(frames)):
            f.write(f"  {var_name}_FRAME_{i},\n")
        f.write("};\n\n")
        
        f.write(f"const GifAnimation ANIM_{var_name} = {{\n")
        f.write(f"  {var_name}_FRAMES,\n")
        f.write(f"  {var_name}_PALETTE,\n")
        f.write(f"  {w}, {h},\n")
        f.write(f"  {len(frames)},\n")
        try:
            duration = img.info['duration']
            if duration == 0: duration = 100
        except:
            duration = 100
        f.write(f"  {duration} // frame duration ms\n")
        f.write("};\n\n")
        
        f.write(f"#endif // {var_name}_H\n")
    print("Done!")

if __name__ == '__main__':
    if len(sys.argv) < 3:
        print("Usage: python gif_to_sprite.py <input.gif> <out_name>")
    else:
        process_gif(sys.argv[1], sys.argv[2])
