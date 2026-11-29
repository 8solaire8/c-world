#include "base/base_inc.h"
#include "window/window_inc.h"
#include "audio/audio_inc.h"
#include "render/render_inc.h"

#ifdef OS_WINDOWS
#include "win32/win32_inc.h"
#elif OS_LINUX
#include "linux/linux_inc.h"
#endif

#include "base/base_inc.c"
#include "window/window_inc.c"
#include "audio/audio_inc.c"
#include "render/render_inc.c"


#ifdef OS_WINDOWS
#include "win32/win32_inc.c"
#elif OS_LINUX
#include "linux/linux_inc.c"
#endif


global Arena *gm_scene_arena;


typedef struct Entity Entity;
struct Entity
{
    S32 x;
    S32 y;
    
    S32 w, h;
    
    U32 health;
    Colour colour;
};

typedef struct EntityList EntityList;
struct EntityList
{
    U64 v;
};

typedef struct Scene Scene;
struct Scene
{
    String8 name;
    String8 path;
    
    EntityList ents;
};

EntityList *scene_load(Arena *arena, String8 scene_name)
{
    
};

void entities_render(Entity *entity_list)
{
    
}

#ifdef OS_WINDOWS
int WINAPI 
wWinMain(HINSTANCE instance, HINSTANCE h_instance, PWSTR cmd, S32 show) 
#elif OS_LINUX
int main(int argv, char* argc) 
#endif
{
    context_create(0, 1);
    os_create_subsystem();
    ad_audio_system_create();
    
    
    Window window = window_create(str8_lit("The Adventures of Drosten"), 1920, 1080);
    renderer_create(window);
    
    gm_scene_arena = arena_create();
    Entity* scene = push_array(gm_scene_arena, Entity, 1000);
    
    S32 x, y = 0;
    
    for(bool running = 1; running;)
    {
        ArenaTemp temp = scratch_begin();
        OS_EventList* event_list = os_event_list_create(temp.arena); 
        
        os_events_get(event_list);
        
        for( U64 idx = 0; idx < event_list->count; ++idx)
        {
            OS_Event *event = &event_list->events[idx];
            
            switch(event->kind)
            {
                case OS_EventKind_Quit: running = false; break;
                case OS_EventKind_MouseDown:
                {
                    
                }break;
                case OS_EventKind_MouseMove:
                {
                    x = event->x;
                    y = event->y;
                } break;
            }
        }
        
        frame_begin(window);
        
        push_rect(100, 50, 30, 30, (Colour){1.0f,0.0f,0.0f,1.0f});
        
        push_rect((F32)x, (F32)y, 300, 250, (Colour){0.0f,1.0f,1.0f,1.0f});
        
        push_rect(500, 500, 30, 30, (Colour){0.0f,0.0f,1.0f,1.0f});
        
        frame_end();
        
        scratch_end(temp);
    }
    
    return 0;
}

