#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>

/* Forward declaration */
typedef struct Memory Memory;

/* Graphics mode information */
typedef struct {
    int mode;
    int width;
    int height;
    int colors;
    const char *description;
} GraphicsMode;

/* Graphics state */
typedef struct Graphics Graphics;

/* Initialize and destroy graphics */
Graphics *graphics_create();
void graphics_free(Graphics *gfx);

/* Graphics mode management */
int graphics_set_mode(Graphics *gfx, int mode);
int graphics_get_mode(Graphics *gfx);

/* Drawing operations */
void graphics_plot(Graphics *gfx, int x, int y);
void graphics_drawto(Graphics *gfx, int x, int y);
void graphics_clear(Graphics *gfx);

/* Color management */
void graphics_set_color(Graphics *gfx, int color);
int graphics_get_color(Graphics *gfx);
void graphics_set_palette_color(Graphics *gfx, int register_num, int hue, int luminance);
void graphics_update_palette(Graphics *gfx, Memory *mem);

/* Position management */
void graphics_position(Graphics *gfx, int x, int y);
int graphics_locate_x(Graphics *gfx);
int graphics_locate_y(Graphics *gfx);

/* Update display */
void graphics_present(Graphics *gfx);
int graphics_should_quit(Graphics *gfx);
void graphics_poll_events(Graphics *gfx);

#endif /* GRAPHICS_H */
