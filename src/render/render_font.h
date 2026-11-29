/* date = November 14th 2026 1:28 pm */

#ifndef FONT_H
#define FONT_H

#define FONT_HEIGHT 34.0f

#include "def.h"
#include "stb_truetype.h"

struct Font
{
    stbtt_fontinfo info;
    F32 scale;
    U8* buff;
};


Font font_load(const char* path);

bool is_ascii(S32 c);

#endif //FONT_H
