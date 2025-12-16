#include "audio.h"
#include <SDL2/SDL.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define NUM_CHANNELS 4
#define BUFFER_SIZE 4096

/* Single voice/channel state */
typedef struct {
    int active;
    int pitch;           /* 0-255 */
    int distortion;      /* 0-15 (waveform type) */
    int volume;          /* 0-15 */
    float phase;         /* Current phase for wave generation */
    float frequency;     /* Calculated frequency in Hz */
} VoiceState;

struct Audio {
    SDL_AudioDeviceID device;
    SDL_AudioSpec spec;
    VoiceState voices[NUM_CHANNELS];
    int initialized;
};

/* Convert Atari pitch value to frequency
 * Atari POKEY formula (simplified): freq = clock / (pitch + 1)
 * Using approximate values for reasonable sounds
 */
static float pitch_to_frequency(int pitch) {
    if (pitch == 0) return 0.0f;

    /* Atari POKEY clock ~1.79 MHz, divide by 28 for audio clock */
    /* This gives us a frequency range from ~30 Hz to ~15 kHz */
    float base_clock = 63920.0f;
    float freq = base_clock / (float)(pitch + 1);

    /* Clamp to reasonable audio range */
    if (freq < 20.0f) freq = 20.0f;
    if (freq > 20000.0f) freq = 20000.0f;

    return freq;
}

/* Generate audio samples for all active voices */
static void audio_callback(void *userdata, Uint8 *stream, int len) {
    Audio *audio = (Audio *)userdata;
    Sint16 *buffer = (Sint16 *)stream;
    int samples = len / sizeof(Sint16);

    /* Clear buffer */
    memset(stream, 0, len);

    /* Mix all active voices */
    for (int v = 0; v < NUM_CHANNELS; v++) {
        VoiceState *voice = &audio->voices[v];

        if (!voice->active || voice->volume == 0) continue;
        if (voice->frequency < 20.0f) continue;

        float phase_increment = voice->frequency / (float)SAMPLE_RATE;
        float amplitude = (voice->volume / 15.0f) * 8192.0f; /* Scale volume */

        for (int i = 0; i < samples; i++) {
            float sample = 0.0f;

            /* Generate waveform based on distortion type */
            switch (voice->distortion & 0xE) {  /* Use upper 3 bits */
                case 0x0:  /* Pure tone (square wave) */
                case 0x2:
                case 0x4:
                    sample = (voice->phase < 0.5f) ? 1.0f : -1.0f;
                    break;

                case 0x6:  /* Buzz/noise (approximation with triangle) */
                case 0x8:
                    sample = (voice->phase < 0.5f) ?
                             (voice->phase * 4.0f - 1.0f) :
                             (3.0f - voice->phase * 4.0f);
                    break;

                case 0xA:  /* Pure tone with different duty cycle */
                case 0xC:
                    sample = (voice->phase < 0.25f) ? 1.0f : -1.0f;
                    break;

                case 0xE:  /* Noise (pseudo-random) */
                default:
                    /* Simple noise using phase as seed */
                    sample = ((int)(voice->phase * 32767.0f) % 2) ? 1.0f : -1.0f;
                    break;
            }

            /* Apply amplitude and mix */
            Sint16 value = (Sint16)(sample * amplitude);
            buffer[i] = (Sint16)(buffer[i] + value / NUM_CHANNELS);

            /* Advance phase */
            voice->phase += phase_increment;
            if (voice->phase >= 1.0f) {
                voice->phase -= 1.0f;
            }
        }
    }
}

Audio *audio_create() {
    Audio *audio = malloc(sizeof(Audio));
    if (!audio) return NULL;

    memset(audio, 0, sizeof(Audio));

    /* Initialize SDL audio if not already done */
    if (SDL_WasInit(SDL_INIT_AUDIO) == 0) {
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) {
            free(audio);
            return NULL;
        }
    }

    /* Set up audio specification */
    SDL_AudioSpec want;
    SDL_zero(want);
    want.freq = SAMPLE_RATE;
    want.format = AUDIO_S16SYS;
    want.channels = 1;  /* Mono */
    want.samples = BUFFER_SIZE;
    want.callback = audio_callback;
    want.userdata = audio;

    /* Open audio device */
    audio->device = SDL_OpenAudioDevice(NULL, 0, &want, &audio->spec, 0);
    if (audio->device == 0) {
        free(audio);
        return NULL;
    }

    /* Initialize voice states */
    for (int i = 0; i < NUM_CHANNELS; i++) {
        audio->voices[i].active = 0;
        audio->voices[i].pitch = 0;
        audio->voices[i].distortion = 0;
        audio->voices[i].volume = 0;
        audio->voices[i].phase = 0.0f;
        audio->voices[i].frequency = 0.0f;
    }

    audio->initialized = 1;

    /* Start playing (audio callback will be called) */
    SDL_PauseAudioDevice(audio->device, 0);

    return audio;
}

void audio_free(Audio *audio) {
    if (!audio) return;

    if (audio->initialized && audio->device != 0) {
        SDL_CloseAudioDevice(audio->device);
    }

    free(audio);
}

void audio_sound(Audio *audio, int voice, int pitch, int distortion, int volume) {
    if (!audio || !audio->initialized) return;
    if (voice < 0 || voice >= NUM_CHANNELS) return;

    /* Clamp parameters to valid ranges */
    pitch = pitch < 0 ? 0 : (pitch > 255 ? 255 : pitch);
    distortion = distortion < 0 ? 0 : (distortion > 15 ? 15 : distortion);
    volume = volume < 0 ? 0 : (volume > 15 ? 15 : volume);

    /* Lock audio to prevent conflicts with callback */
    SDL_LockAudioDevice(audio->device);

    VoiceState *v = &audio->voices[voice];
    v->pitch = pitch;
    v->distortion = distortion;
    v->volume = volume;
    v->frequency = pitch_to_frequency(pitch);
    v->active = (volume > 0 && pitch > 0) ? 1 : 0;
    v->phase = 0.0f;  /* Reset phase for clean start */

    SDL_UnlockAudioDevice(audio->device);
}

void audio_stop_channel(Audio *audio, int voice) {
    if (!audio || !audio->initialized) return;
    if (voice < 0 || voice >= NUM_CHANNELS) return;

    SDL_LockAudioDevice(audio->device);
    audio->voices[voice].active = 0;
    audio->voices[voice].volume = 0;
    SDL_UnlockAudioDevice(audio->device);
}

void audio_stop_all(Audio *audio) {
    if (!audio || !audio->initialized) return;

    SDL_LockAudioDevice(audio->device);
    for (int i = 0; i < NUM_CHANNELS; i++) {
        audio->voices[i].active = 0;
        audio->voices[i].volume = 0;
    }
    SDL_UnlockAudioDevice(audio->device);
}

void audio_update_from_memory(Audio *audio, int addr, int value) {
    if (!audio || !audio->initialized) return;

    /* POKEY sound registers: 53760-53768
     * 53760: Channel 0 frequency
     * 53761: Channel 0 control
     * 53762: Channel 1 frequency
     * 53763: Channel 1 control
     * etc.
     */

    /* Determine which channel and register */
    int offset = addr - 53760;
    if (offset < 0 || offset > 8) return;

    int channel = offset / 2;
    int is_freq = (offset % 2) == 0;

    if (channel >= NUM_CHANNELS) return;

    SDL_LockAudioDevice(audio->device);

    if (is_freq) {
        /* Frequency register */
        audio->voices[channel].pitch = value;
        audio->voices[channel].frequency = pitch_to_frequency(value);
    } else {
        /* Control register (distortion + volume) */
        audio->voices[channel].distortion = (value >> 4) & 0xF;
        audio->voices[channel].volume = value & 0xF;
        audio->voices[channel].active = (audio->voices[channel].volume > 0 &&
                                         audio->voices[channel].pitch > 0) ? 1 : 0;
    }

    SDL_UnlockAudioDevice(audio->device);
}
