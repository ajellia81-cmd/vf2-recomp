"""Expose the pinned SDL Metal renderer's texture to the VF2 window colour pass."""
from pathlib import Path
import sys

source = Path(sys.argv[1]) / "src/render/metal/SDL_render_metal.m"
original = "        texture->internal = (void *)CFBridgingRetain(texturedata);\n"
patched = original + '''
#ifdef SDL_PLATFORM_IOS
        // Borrowed pointer: the SDL texture's native object retains it.
        SDL_SetPointerProperty(SDL_GetTextureProperties(texture), "vf2.texture.metal", (__bridge void *)mtltexture);
#endif
'''
text = source.read_text()
if patched not in text:
    if text.count(original) != 1:
        raise RuntimeError("SDL Metal texture constructor changed")
    source.write_text(text.replace(original, patched))
