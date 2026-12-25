#pragma once
#include <SDL.h>
#include <vector>
#include "extern.h"

namespace {
struct Mixer {
    SDL_AudioDeviceID device = 0;
    struct Sample {
        std::vector<Uint8> pcm;
        size_t cursor = 0;
        int volume = 0;
        bool playing = false;
    } samples[Audio::NumSoundTypes];

    static void callback(void *user, Uint8 *out, int length) {
        auto &self = *static_cast<Mixer*>(user);
        SDL_memset(out, 0, length);
        for (int i=0; i<Audio::NumSoundTypes; ++i) {
            Sample &s = self.samples[i];
            int pos = 0;
            while (s.playing && pos < length) {
                int count = std::min(size_t(length-pos), s.pcm.size()-s.cursor);
                SDL_MixAudioFormat(out+pos,s.pcm.data()+s.cursor,AUDIO_S16SYS,count,s.volume);
                pos += count;
                s.cursor += count;
                if (s.cursor == s.pcm.size()) {
                    s.cursor = 0;
                    s.playing = i >= Audio::MusicGame;
                }
            }
        }
    }

    void open(const char **paths) {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO)) return;
        SDL_AudioSpec spec = {};
        spec.freq=44100; spec.format=AUDIO_S16SYS; spec.channels=2; spec.samples=1024;
        spec.callback=callback; spec.userdata=this;
        device=SDL_OpenAudioDevice(nullptr,0,&spec,nullptr,0);
        if (!device) return;
        for (int i=0; i<Audio::NumSoundTypes; ++i) {
            SDL_AudioSpec src;
            Uint8 *bytes;
            Uint32 n;
            if (!SDL_LoadWAV(dataLoc(paths[i]), &src, &bytes, &n)) continue;
            SDL_AudioCVT cvt = {};
            if (SDL_BuildAudioCVT(&cvt,src.format,src.channels,src.freq,spec.format,2,spec.freq)>=0) {
                auto &pcm=samples[i].pcm;
                pcm.resize(size_t(n)*cvt.len_mult);
                SDL_memcpy(pcm.data(),bytes,n);
                cvt.buf=pcm.data(); cvt.len=n;
                if (SDL_ConvertAudio(&cvt)==0) pcm.resize(cvt.len_cvt);
                else pcm.clear();
            }
            SDL_FreeWAV(bytes);
        }
        SDL_PauseAudioDevice(device,0);
    }

    void play(Audio::SoundType type, float volume) {
        if (!device || type < 0 || type >= Audio::NumSoundTypes) return;
        SDL_LockAudioDevice(device);
        if (type>=Audio::MusicGame)
            samples[Audio::MusicMenu].playing=samples[Audio::MusicGame].playing=false;
        Sample &s=samples[type];
        s.volume=int(volume*SDL_MIX_MAXVOLUME);
        s.cursor=0;
        s.playing=!s.pcm.empty();
        SDL_UnlockAudioDevice(device);
    }
} mixer;
}
