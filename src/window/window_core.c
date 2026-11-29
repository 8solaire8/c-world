
internal OS_EventList *
os_event_list_create(Arena *arena)
{
    OS_EventList *event_list = push_struct_zero(arena, OS_EventList);
    event_list->events = push_array_zero(arena, OS_Event, 256);
    event_list->capacity = 256;
    return event_list;
}

internal void
os_push_event(OS_EventList *evts, OS_Event event)
{
    if(evts->count < evts->capacity)
    {
        evts->events[evts->count++] = event;
    }
}