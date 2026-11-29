#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "dxguid.lib")

const CLSID CLSID_MMDeviceEnumerator = {0xBCDE0395, 0xE52F, 0x467C, {0x8E,0x3D,0xC4,0x57,0x92,0x91,0x69,0x2E}};
const IID   IID_IMMDeviceEnumerator  = {0xA95664D2, 0x9614, 0x4F35, {0xA7,0x46,0xDE,0x8D,0xB6,0x36,0x17,0xE6}};
const IID   IID_IAudioClient         = {0x1CB9AD4C, 0xDBFA, 0x4C32, {0xB1,0x78,0xC2,0xF5,0x68,0xA7,0x03,0xB2}};
const IID   IID_IAudioRenderClient   = {0xF294ACFC, 0x3146, 0x4483, {0xA7,0xBF,0xAD,0xDC,0xA7,0xC2,0x60,0xE2}};



typedef struct W32_AudioState W32_AudioState;
struct W32_AudioState
{
    IMMDevice* renderer;
    IAudioClient* render_client;
    IAudioRenderClient* render_service;
    HANDLE audio_event;
    WAVEFORMATEX* format;
};

global W32_AudioState w32_audio_state = {0};

// TODO: have it work if sound source changes
// TODO: implementing of the pushing of audio
internal void
ad_os_audio_system_create() 
{
    IMMDeviceEnumerator* enumerator = NULL;
    w32_audio_state.audio_event = CreateEvent(NULL, FALSE, FALSE, NULL);
    
    Assert(w32_audio_state.audio_event != NULL);
    
    HRESULT hr;
    
    hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    Assert(SUCCEEDED(hr));
    
    hr = CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (void**)&enumerator);
    Assert(SUCCEEDED(hr));
    
    hr = IMMDeviceEnumerator_GetDefaultAudioEndpoint(enumerator, eRender, eConsole, &w32_audio_state.renderer);
    
    IMMDeviceEnumerator_Release(enumerator);
    Assert(SUCCEEDED(hr));
    
    hr = IMMDevice_Activate(w32_audio_state.renderer, &IID_IAudioClient, CLSCTX_ALL, NULL, (void**)&w32_audio_state.render_client);
    Assert(SUCCEEDED(hr));
    
    
    hr = IAudioClient_GetMixFormat(w32_audio_state.render_client, &w32_audio_state.format);
    Assert(SUCCEEDED(hr));
    
    hr = IAudioClient_Initialize(w32_audio_state.render_client, 
                                 AUDCLNT_SHAREMODE_SHARED,
                                 AUDCLNT_STREAMFLAGS_EVENTCALLBACK,
                                 0, 0,
                                 w32_audio_state.format,
                                 NULL);
    Assert(SUCCEEDED(hr));
    
    hr = IAudioClient_SetEventHandle(w32_audio_state.render_client, w32_audio_state.audio_event);
    Assert(SUCCEEDED(hr));
    
    
    hr = IAudioClient_GetService(w32_audio_state.render_client, &IID_IAudioRenderClient, (void**)&w32_audio_state.render_service);
    Assert(SUCCEEDED(hr));
    
}


internal DWORD WINAPI
win32_audio_thread(LPVOID arg)
{
    HRESULT hr;
    hr = IAudioClient_Start(w32_audio_state.render_client);
    
    if(!SUCCEEDED(hr))
    {
        return 1;
    }
    
    F32 phase = 0;
    //DWORD flags;
    BYTE* buffer;
    
    U32 bufferFrames, padding;
    IAudioClient_GetBufferSize(w32_audio_state.render_client, &bufferFrames);
    
    while (true) 
    {
        DWORD wait = WaitForSingleObject(w32_audio_state.audio_event, INFINITE);
        
        if (wait != WAIT_OBJECT_0)
        {
            break;
        }
        
        IAudioClient_GetCurrentPadding(w32_audio_state.render_client, &padding);
        U32 nFrames = bufferFrames - padding;
        
        if (nFrames == 0)
        {
            continue;
        }
        
        hr = IAudioRenderClient_GetBuffer(w32_audio_state.render_service, nFrames, &buffer);
        if (!SUCCEEDED(hr))
    	{ 
            continue;
        }
        
        gen_sign_wave_buff(440.0f, (F32*)buffer, &phase,
                           w32_audio_state.format->nChannels,
                           nFrames, 
                           (F32)w32_audio_state.format->nSamplesPerSec);
        
        
        hr = IAudioRenderClient_ReleaseBuffer(w32_audio_state.render_service, nFrames, 0);
    }
    
    return 0;
}


internal void 
ad_audio_thread_start()
{
    HANDLE thread = CreateThread(NULL, 0, win32_audio_thread, NULL, 0, NULL);
    
}

internal void
audio_release()
{
    IAudioRenderClient_Release(w32_audio_state.render_service);
    IAudioClient_Stop(w32_audio_state.render_client);
    IAudioClient_Release(w32_audio_state.render_client);
    IMMDevice_Release(w32_audio_state.renderer);
    CoUninitialize();
}