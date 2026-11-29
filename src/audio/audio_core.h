#ifndef AUDIO_CORE_H
#define AUDIO_CORE_H

typedef struct Sound Sound;
struct Sound
{
    U64 size;
    U32 id;
    F32* data;
    
    Sound* next;
};

typedef struct PlayingSound PlayingSound;
struct PlayingSound
{
    U64  pos;
    U32  id;
    bool finished;
    
    Sound* next;
};


typedef struct 
{
    U32 sound_id;
    U32 volume;
    bool should_play;
} AudioCmd;

internal void sound_play(U32 id);
internal void sound_stop(U32 id);

internal void ad_sounds_load();
internal void ad_audio_system_create();
internal void ad_os_audio_system_create();
internal void ad_audio_system_release();

internal void ad_audio_thread_start();

internal bool is_audio_file();

#endif //AUDIO_CORE_H
