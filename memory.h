#ifndef MEMORY_H
#define MEMORY_H

#include "graphics.h"

/* Forward declaration */
typedef struct Audio Audio;

/* Virtual memory system for Atari BASIC PEEK/POKE */

/* Common Atari memory locations:
 * 710-712: Background/border colors
 * 752-767: Color registers (SETCOLOR)
 * 764: Keyboard code
 * 53248-53760: POKEY sound registers
 */

#define MEMORY_SIZE 65536  /* 64K memory space */

/* Well-known Atari memory locations */
#define ADDR_COLOR_BG1  710   /* Background color 1 */
#define ADDR_COLOR_BG2  711   /* Background color 2 */
#define ADDR_COLOR_BORDER 712 /* Border color */
#define ADDR_COLOR_REG0 708   /* Color register 0 */
#define ADDR_COLOR_REG1 709   /* Color register 1 */
#define ADDR_COLOR_REG2 710   /* Color register 2 */
#define ADDR_COLOR_REG3 711   /* Color register 3 */
#define ADDR_COLOR_REG4 712   /* Color register 4 */
#define ADDR_KEYBOARD   764   /* Last key pressed */

/* POKEY sound chip registers */
#define ADDR_SOUND_FREQ1  53760  /* Channel 1 frequency */
#define ADDR_SOUND_FREQ2  53762  /* Channel 2 frequency */
#define ADDR_SOUND_FREQ3  53764  /* Channel 3 frequency */
#define ADDR_SOUND_FREQ4  53766  /* Channel 4 frequency */
#define ADDR_SOUND_CTRL1  53761  /* Channel 1 control */
#define ADDR_SOUND_CTRL2  53763  /* Channel 2 control */
#define ADDR_SOUND_CTRL3  53765  /* Channel 3 control */
#define ADDR_SOUND_CTRL4  53767  /* Channel 4 control */
#define ADDR_SOUND_AUDCTL 53768  /* Audio control */

typedef struct Memory Memory;

/* Create and destroy memory */
Memory *memory_create();
void memory_free(Memory *mem);

/* PEEK and POKE operations */
int memory_peek(Memory *mem, int addr);
void memory_poke(Memory *mem, int addr, int value);

/* Link memory to graphics system for special addresses */
void memory_set_graphics(Memory *mem, Graphics *gfx);

/* Link memory to audio system for sound registers */
void memory_set_audio(Memory *mem, Audio *audio);

#endif /* MEMORY_H */
