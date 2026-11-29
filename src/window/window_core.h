#ifndef WINDOW_H
#define WINDOW_H

typedef struct Window Window;

struct Window
{
    U64 u64[1];
};

typedef enum OS_EventKind
{
    OS_EventKind_Null,
    OS_EventKind_Quit,
    OS_EventKind_Resize,
    OS_EventKind_KeyDown,
    OS_EventKind_KeyUp,
    OS_EventKind_Text,
    OS_EventKind_MouseMove,
    OS_EventKind_MouseDown,
    OS_EventKind_MouseUp,
    OS_EventKind_COUNT
} OS_EventKind;

typedef enum OS_Key
{
    OS_Key_Null,
    OS_Key_Escape, 
    OS_Key_Space,
    OS_Key_Enter,
    OS_Key_Left, 
    OS_Key_Right, 
    OS_Key_Up, 
    OS_Key_Down,
    OS_Key_A,
    OS_Key_B,
    OS_Key_C,
    OS_Key_D,
    OS_Key_E,
    OS_Key_F,
    OS_Key_G,
    OS_Key_H,
    OS_Key_I,
    OS_Key_J,
    OS_Key_K,
    OS_Key_L,
    OS_Key_M,
    OS_Key_N,
    OS_Key_O,
    OS_Key_P,
    OS_Key_Q,
    OS_Key_R,
    OS_Key_S,
    OS_Key_T,
    OS_Key_U,
    OS_Key_V,
    OS_Key_W,
    OS_Key_X,
    OS_Key_Y,
    OS_Key_Z,
    OS_Key_MouseLeft, 
    OS_Key_MouseRight, 
    OS_Key_MouseMiddle,
    OS_Key_COUNT
} OS_Key;

typedef struct OS_Event OS_Event;
struct OS_Event
{
    OS_EventKind kind;
    OS_Key key; 
    U32 character;
    S32 x, y;
    S32 width, height;
};

typedef struct OS_EventList OS_EventList;
struct OS_EventList
{
    OS_Event* events;
    U64 count;
    U64 capacity;
};

internal void os_events_get(OS_EventList*evts);

internal void os_push_event(OS_EventList *evts, OS_Event event);
internal OS_EventList *os_event_list_create(Arena *arena);

Window window_create(String8 name, U64 width, U64 height);
void window_release(Window window);

#endif //WINDOW_MANAGER_H
