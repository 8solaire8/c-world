internal W32_Window*
w32_window_from_handle(Window handle)
{
    W32_Window* window = (W32_Window*)handle.u64[0];
    return window;
}

internal void
get_window_size(Window handle, F32* width, F32* hight )
{
    W32_Window* window = w32_window_from_handle(handle);
    RECT rect;
    if ( GetWindowRect(window->hwnd, &rect) )
    {
        *width = (F32)(rect.right - rect.left);
        *hight = (F32)(rect.bottom - rect.top);
    }
    
}

global OS_EventList* win32_temp_event_list = NULL;

LRESULT CALLBACK 
WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    OS_Event event = {0};
    if(uMsg >= WM_MOUSEFIRST && uMsg <= WM_MOUSELAST)
    {
        event.x = GET_X_LPARAM(lParam);
        event.y = GET_Y_LPARAM(lParam);
        switch(uMsg)
        {
            case WM_MBUTTONDOWN:
            {
                event.kind = OS_EventKind_MouseDown;
                event.key = OS_Key_MouseMiddle;
            } break;
            case WM_RBUTTONDOWN:
            {
                event.kind = OS_EventKind_MouseDown;
                event.key = OS_Key_MouseRight;
            } break;
            case WM_LBUTTONDOWN:
            {
                event.kind = OS_EventKind_MouseDown;
                event.key = OS_Key_MouseLeft;
            } break;
            case WM_MOUSEMOVE:
            {
                event.kind = OS_EventKind_MouseMove;
            }break;
            
        }
        os_push_event(win32_temp_event_list, event);
        return 0;
    }
    switch (uMsg)
    {
        case WM_DESTROY:
        {
            event.kind = OS_EventKind_Quit;
            os_push_event(win32_temp_event_list, event);
            return 0;
        } break;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

internal void
os_events_get(OS_EventList* evts)
{
    win32_temp_event_list = evts;
    MSG msg = {0};
    if(PeekMessageW(&msg, 0, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

internal Window
window_create(String8 name, U64 width, U64 hight)
{
    Window handle = {0};
    handle.u64[0] = IntFromPtr((push_struct_zero(w32_state.arena, W32_Window)));
    
    
    
    W32_Window* window = w32_window_from_handle(handle);
    window->instance = GetModuleHandle(NULL);
    
    WNDCLASS wc = { 0 };
    
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = window->instance;
    wc.lpszClassName = str8_to_wchar(w32_state.arena, name);
    
    RegisterClass(&wc);
    
    window->hwnd = CreateWindowEx
    (
     0,                              // Optional window styles.
     wc.lpszClassName,                     // Window class
     wc.lpszClassName,
     WS_OVERLAPPEDWINDOW,            // Window style
     
     // Size and position
     CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
     NULL,       // Parent window   
     NULL,       // Menu
     window->instance,  // Instance handle
     NULL        // Additional application data
     );
    
    ShowWindow(window->hwnd, 1);
    return handle;
}

