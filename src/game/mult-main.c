
DWORD WINAPI 
EntryPoint(LPVOID parameter)
{
    LaneContext* args = (LaneContext*)parameter;
    
    g_lane_context.id            = args->id;
    g_lane_context.count         = args->count;
    g_lane_context.barrier       = args->barrier;
    g_lane_context.shared_buffer = args->shared_buffer;
    
    arena_create(&g_lane_context.arena, PAGES(5000));
    
    U32 channels;
    U32 sample_rate;
    U64 frame_number;
    drwav wav;
    
    
    F32* samples = NULL;
    
    if (lane_idx() == 0)
    {    
        
    }
    
    lane_sync_u64(&samples, 0);
    
    F32* mono_out = NULL;
    
    if (lane_idx() == 0)
    {
        mono_out = arena_alloc(&g_lane_context.arena, frame_number * sizeof(F32));
    }
    
    lane_sync_u64(&mono_out, 0);
    
    LaneRange lr = lane_range(frame_number);
    
    if (lane_idx() == 0) {
        printf("LaneRanges: min = %d, max = %d\n", lr.min, lr.max);
    }
    
    stereo_to_mono(mono_out + lr.min, samples + lr.min, lane_width(lr));
    
    lane_sync();
    
    
    FIR_State fir = { 0 };
    F32* output = NULL;
    
    if (lane_idx() == 0)
    {
        output = arena_alloc(&g_lane_context.arena, frame_number * sizeof(F32));
    }
    
    lane_sync_u64(&output, 0);
    
    //printf("Address: %p\n", (void*)output);
    
    FIR_filter(&fir, output + lr.min, mono_out + lr.min, lane_width(lr));
    
    lane_sync();
    arena_clear(&g_lane_context.arena);
}


global UINT64 g_shared_buffer;
global Barrier g_barrier;

int 
main(int argv, char* argc)
{  
    DWORD count = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    
    
    barrier_init(&g_barrier, CPU_NUMBER);
    
    HANDLE hThread[CPU_NUMBER];
    LaneContext ctx[CPU_NUMBER];
    
    for (int i = 0; i < CPU_NUMBER; ++i)
    {
        ctx[i].id = i;
        ctx[i].count = CPU_NUMBER;
        ctx[i].barrier = &barrier;
        ctx[i].shared_buffer = &shared_buffer;
        hThread[i] = CreateThread(
                                  NULL,              // Default security
                                  0,                 // Default stack size
                                  EntryPoint,        // Thread function
                                  (LPVOID) & ctx[i], // Parameter
                                  0,                 // Run immediately
                                  NULL               // Thread ID
                                  );
    }
    
    DWORD waitResult = WaitForMultipleObjects(
                                              CPU_NUMBER,    // Count of handles
                                              hThread,         // Array of handles
                                              TRUE,           // TRUE = Wait for ALL objects
                                              INFINITE        // Wait indefinitely
                                              );
	return 0;
}