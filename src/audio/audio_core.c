typedef struct AD_State AD_State;
struct AD_State
{
    Sound* sounds;
    AudioCmd audio_cmd;
    PlayingSound* playing_sounds;
    
    Arena *arena;
};

global AD_State ad_state = {0};


internal void 
stereo_to_mono(F32* output, const F32* input, U64 frame_count)
{
    for (U64 i = 0; i < frame_count; ++i)
    {
        F32 left = input[i * 2];
        F32 right = input[i * 2 + 1];
        
        output[i] = (left + right) * 0.5f;
    }
}



internal void
gen_sign_wave_buff(F32 frequency, F32* samples, F32* phase, U32 channels, U64 nFrames, F32 samples_per_second)
{
    
    for (U64 i = 0; i < nFrames; ++i) 
    {
        F32 sample = sinf(*phase) * 0.1f;
        
        for (U64 c = 0; c < channels; ++c ) 
        {
            samples[i * channels + c] = sample;
        }
        
        *phase += ((F32)tau32 * frequency) / samples_per_second;
        
        if (*phase >= tau32) 
        {
            *phase -= (F32)tau32;
        }
    }
}

internal
bool 
is_audio_file(const char *filename)
{
    const char *ext = strrchr(filename, '.');
    return ext &&
    (_stricmp(ext, ".ogg") == 0 || _stricmp(ext, ".wav") == 0);
}



internal void 
sound_play(U32 id)
{
    
}

internal void
sound_stop(U32 id)
{
    
}

internal void
ad_sounds_load()
{
    ArenaTemp temp = scratch_begin();
    
    WIN32_FIND_DATAA entry;
    HANDLE find = FindFirstFileA("res\\sound\\*", &entry);
    
    assert(find != INVALID_HANDLE_VALUE);
    
    ad_state.sounds = push_array_zero(ad_state.arena, Sound, 256);
    
    U32 sound_idx = 0;
    do {
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            continue;
        }
        if (is_audio_file(entry.cFileName))
        {
            // open file and read it into sound
            Sound* s = &ad_state.sounds[sound_idx++];
            s->id = sound_idx;
            String8 str = str8_cstring(entry.cFileName);
            s->size = wav_size(str);
            
            s->data = push_array(ad_state.arena, F32, s->size);
            wav_load(s->data, str);
        }
        
    } while (FindNextFileA(find, &entry));
    FindClose(find);
    
    scratch_end(temp);
}

internal void 
ad_audio_system_create()
{
    ad_state.arena = arena_create();
    ad_sounds_load();
    ad_os_audio_system_create();
    ad_audio_thread_start();
}
