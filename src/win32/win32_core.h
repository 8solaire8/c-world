#ifndef WIN32_CORE_H
#define WIN32_CORE_H

typedef struct W32_State W32_State;
struct W32_State
{
    Arena *arena;
};


global W32_State w32_state = {0};

#endif //WIN32_CORE_H
