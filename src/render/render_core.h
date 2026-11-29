#ifndef RENDER_CORE_H
#define RENDER_CORE_H

typedef struct Colour Colour;
struct Colour 
{
    F32 r, g, b, a;
};


internal bool renderer_create(Window window);
internal void renderer_release();


internal void push_rect( F32 x, F32 y, F32 width, F32 hight, Colour colour);

internal void frame_begin(Window window);
internal void frame_end();


#endif //RENDER_CORE_H
