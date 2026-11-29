#include <stdio.h>
#include <stdlib.h>

#include "font.h"
#include "def.h"


bool 
is_ascii(S32 c)
{
    return c >= 32 && c <= 126;
}


Font
font_load(const char* path)
{
    Font font = {0};
    FILE* file = fopen(path, "rb");
    if (!file) return font;
    
    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return font;
    }
    
    U64 size = ftell(file);
    if (size <= 0 || fseek(file, 0, SEEK_SET) != 0)
    {
        fclose(file);
        return font;
    }
    
    font.buff = malloc(size);
    
    if (!font.buff)
    {
        fclose(file);
        return font;
    }
    
    size_t bytes_read = fread(font.buff, 1, size, file);
    fclose(file);
    
    if (bytes_read != size ||
        !stbtt_InitFont(&font.info, font.buff, 0))
    {
        free(font.buff);
        font.buff = NULL;
        return font;
    }
    
    font.scale = stbtt_ScaleForPixelHeight( &font.info, FONT_HEIGHT);
    return font;
}