#include "memory.h"
#include "audio.h"
#include <stdlib.h>
#include <string.h>

struct Memory {
    unsigned char data[MEMORY_SIZE];
    Graphics *gfx;  /* Link to graphics for special addresses */
    Audio *audio;   /* Link to audio for sound registers */
};

Memory *memory_create() {
    Memory *mem = malloc(sizeof(Memory));
    if (!mem) return NULL;

    /* Initialize all memory to 0 */
    memset(mem->data, 0, MEMORY_SIZE);
    mem->gfx = NULL;
    mem->audio = NULL;

    /* Set default color values */
    mem->data[ADDR_COLOR_BG1] = 0;
    mem->data[ADDR_COLOR_BG2] = 0;
    mem->data[ADDR_COLOR_BORDER] = 0;

    return mem;
}

void memory_free(Memory *mem) {
    if (!mem) return;
    free(mem);
}

void memory_set_graphics(Memory *mem, Graphics *gfx) {
    if (!mem) return;
    mem->gfx = gfx;
}

void memory_set_audio(Memory *mem, Audio *audio) {
    if (!mem) return;
    mem->audio = audio;
}

int memory_peek(Memory *mem, int addr) {
    if (!mem) return 0;
    if (addr < 0 || addr >= MEMORY_SIZE) return 0;

    /* Special handling for certain addresses */

    /* Color registers - return current values */
    if (addr >= 708 && addr <= 712) {
        return mem->data[addr];
    }

    /* Keyboard - always return 255 (no key) for now */
    if (addr == ADDR_KEYBOARD) {
        return 255;
    }

    /* Sound registers */
    if (addr >= ADDR_SOUND_FREQ1 && addr <= ADDR_SOUND_AUDCTL) {
        return mem->data[addr];
    }

    /* Default: return stored value */
    return mem->data[addr];
}

void memory_poke(Memory *mem, int addr, int value) {
    if (!mem) return;
    if (addr < 0 || addr >= MEMORY_SIZE) return;

    /* Clamp value to 0-255 */
    value = value & 0xFF;

    /* Store the value */
    mem->data[addr] = value;

    /* Special handling for certain addresses */

    /* Color registers - update graphics system if linked */
    if (addr >= 708 && addr <= 712) {
        /* These affect background/border colors */
        /* Graphics system will use these when rendering */
    }

    /* Sound registers - update audio system if linked */
    if (addr >= ADDR_SOUND_FREQ1 && addr <= ADDR_SOUND_AUDCTL) {
        if (mem->audio) {
            audio_update_from_memory(mem->audio, addr, value);
        }
    }
}
