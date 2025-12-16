#ifndef AUDIO_H
#define AUDIO_H

/* Audio system for Atari BASIC sound generation */

typedef struct Audio Audio;

/* Initialize and destroy audio */
Audio *audio_create();
void audio_free(Audio *audio);

/* Sound generation - Atari BASIC SOUND command
 * voice: 0-3 (4 channels like POKEY)
 * pitch: 0-255 (frequency)
 * distortion: 0-15 (waveform type)
 * volume: 0-15 (loudness)
 */
void audio_sound(Audio *audio, int voice, int pitch, int distortion, int volume);

/* Stop a specific channel or all channels */
void audio_stop_channel(Audio *audio, int voice);
void audio_stop_all(Audio *audio);

/* Update audio state from memory (for POKE support) */
void audio_update_from_memory(Audio *audio, int addr, int value);

#endif /* AUDIO_H */
