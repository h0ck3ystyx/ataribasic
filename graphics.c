#include "graphics.h"
#include "memory.h"
#include <stdlib.h>
#include <stdio.h>

/* Atari BASIC graphics modes (actual Atari resolutions)
 * Mode 0: Text mode (40x24 characters) - no graphics
 * Mode 1: 40x24 pixels, 4 colors
 * Mode 2: 20x12 pixels, 4 colors
 * Mode 3: 40x24 pixels, 4 colors
 * Mode 4: 80x48 pixels, 2 colors
 * Mode 5: 80x48 pixels, 4 colors
 * Mode 6: 160x96 pixels, 2 colors
 * Mode 7: 160x96 pixels, 4 colors
 * Mode 8: 320x192 pixels, 2 colors
 */

static const GraphicsMode GRAPHICS_MODES[] = {
    {0, 320, 192, 1, "Text mode 40x24"},
    {1, 40, 24, 4, "Graphics 40x24, 4 colors"},
    {2, 20, 12, 4, "Graphics 20x12, 4 colors"},
    {3, 40, 24, 4, "Graphics 40x24, 4 colors"},
    {4, 80, 48, 2, "Graphics 80x48, 2 colors"},
    {5, 80, 48, 4, "Graphics 80x48, 4 colors"},
    {6, 160, 96, 2, "Graphics 160x96, 2 colors"},
    {7, 160, 96, 4, "Graphics 160x96, 4 colors"},
    {8, 320, 192, 2, "Graphics 320x192, 2 colors"}
};

#define NUM_MODES (sizeof(GRAPHICS_MODES) / sizeof(GRAPHICS_MODES[0]))

/* Atari color palette (simplified NTSC values) */
static const SDL_Color ATARI_PALETTE[] = {
    {0, 0, 0, 255},         /* 0: Black */
    {255, 255, 255, 255},   /* 1: White */
    {136, 0, 0, 255},       /* 2: Red */
    {255, 119, 119, 255},   /* 3: Light red */
    {0, 136, 0, 255},       /* 4: Green */
    {0, 255, 0, 255},       /* 5: Light green */
    {0, 0, 136, 255},       /* 6: Blue */
    {102, 204, 255, 255},   /* 7: Light blue */
    {204, 204, 0, 255},     /* 8: Yellow */
    {255, 255, 102, 255},   /* 9: Light yellow */
    {204, 102, 0, 255},     /* 10: Orange */
    {255, 179, 102, 255},   /* 11: Light orange */
    {136, 0, 136, 255},     /* 12: Purple */
    {255, 102, 255, 255},   /* 13: Light purple */
    {0, 136, 136, 255},     /* 14: Cyan */
    {102, 255, 255, 255}    /* 15: Light cyan */
};

#define NUM_PALETTE_COLORS (sizeof(ATARI_PALETTE) / sizeof(ATARI_PALETTE[0]))

struct Graphics {
    SDL_Window *window;
    SDL_Renderer *renderer;
    int mode;
    int color;
    int pen_x;
    int pen_y;
    int quit;
    SDL_Color palette[5];  /* Color registers 0-4 */
};

/* Convert Atari hue/luminance to RGB */
static SDL_Color atari_to_rgb(int hue, int luminance) {
    /* Atari hue values: 0-15 for different colors */
    /* Luminance: 0-15 for brightness */

    SDL_Color color;
    color.a = 255;

    /* Base hue colors (simplified Atari palette) */
    static const int hue_colors[16][3] = {
        {128, 128, 128},  /* 0: Gray */
        {228, 163, 75},   /* 1: Gold/Orange */
        {210, 141, 60},   /* 2: Orange */
        {189, 95, 50},    /* 3: Red-Orange */
        {144, 62, 47},    /* 4: Red */
        {134, 54, 119},   /* 5: Purple-Red */
        {99, 54, 177},    /* 6: Purple */
        {73, 70, 205},    /* 7: Blue-Purple */
        {64, 111, 221},   /* 8: Blue */
        {64, 160, 199},   /* 9: Light Blue */
        {80, 199, 146},   /* 10: Cyan */
        {106, 221, 88},   /* 11: Green-Cyan */
        {152, 221, 68},   /* 12: Green */
        {197, 213, 70},   /* 13: Yellow-Green */
        {228, 196, 79},   /* 14: Yellow */
        {235, 184, 88}    /* 15: Light Orange */
    };

    /* Get base color from hue */
    int r = hue_colors[hue & 0xF][0];
    int g = hue_colors[hue & 0xF][1];
    int b = hue_colors[hue & 0xF][2];

    /* Apply luminance (0=darkest, 15=brightest) */
    float lum_factor = (luminance & 0xF) / 15.0f;

    color.r = (Uint8)(r * lum_factor);
    color.g = (Uint8)(g * lum_factor);
    color.b = (Uint8)(b * lum_factor);

    return color;
}

Graphics *graphics_create() {
    Graphics *gfx = malloc(sizeof(Graphics));
    if (!gfx) return NULL;

    /* Initialize SDL */
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        free(gfx);
        return NULL;
    }

    gfx->window = NULL;
    gfx->renderer = NULL;
    gfx->mode = -1;
    gfx->color = 1;  /* Default to white */
    gfx->pen_x = 0;
    gfx->pen_y = 0;
    gfx->quit = 0;

    /* Initialize default palette */
    for (int i = 0; i < 5; i++) {
        gfx->palette[i] = atari_to_rgb(0, 0);  /* Default to black */
    }
    /* Set register 0 to a visible color by default */
    gfx->palette[0] = atari_to_rgb(0, 8);  /* Medium gray */
    gfx->palette[1] = atari_to_rgb(14, 14); /* Bright yellow */

    return gfx;
}

void graphics_free(Graphics *gfx) {
    if (!gfx) return;

    if (gfx->renderer) {
        SDL_DestroyRenderer(gfx->renderer);
    }

    if (gfx->window) {
        SDL_DestroyWindow(gfx->window);
    }

    SDL_Quit();
    free(gfx);
}

int graphics_set_mode(Graphics *gfx, int mode) {
    if (!gfx) return -1;

    /* Mode 0 closes graphics window */
    if (mode == 0) {
        if (gfx->renderer) {
            SDL_DestroyRenderer(gfx->renderer);
            gfx->renderer = NULL;
        }
        if (gfx->window) {
            SDL_DestroyWindow(gfx->window);
            gfx->window = NULL;
        }
        gfx->mode = 0;
        return 0;
    }

    /* Validate mode */
    if (mode < 0 || mode >= (int)NUM_MODES) {
        fprintf(stderr, "Invalid graphics mode: %d\n", mode);
        return -1;
    }

    const GraphicsMode *gmode = &GRAPHICS_MODES[mode];

    /* Destroy existing window if mode changed */
    if (gfx->mode != mode) {
        if (gfx->renderer) {
            SDL_DestroyRenderer(gfx->renderer);
            gfx->renderer = NULL;
        }
        if (gfx->window) {
            SDL_DestroyWindow(gfx->window);
            gfx->window = NULL;
        }
    }

    /* Create window if needed */
    if (!gfx->window) {
        gfx->window = SDL_CreateWindow(
            "Atari BASIC",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            gmode->width * 4,  /* Scale 4x for visibility */
            gmode->height * 4,
            SDL_WINDOW_SHOWN
        );

        if (!gfx->window) {
            fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
            return -1;
        }
    }

    /* Create renderer if needed */
    if (!gfx->renderer) {
        /* Set render scale quality to nearest (pixelated) for retro look */
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

        /* Use software renderer for compatibility (Metal can have issues on macOS) */
        gfx->renderer = SDL_CreateRenderer(
            gfx->window,
            -1,
            SDL_RENDERER_SOFTWARE
        );

        if (!gfx->renderer) {
            fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
            SDL_DestroyWindow(gfx->window);
            gfx->window = NULL;
            return -1;
        }

        /* Set logical size for pixel-perfect scaling */
        SDL_RenderSetLogicalSize(gfx->renderer, gmode->width, gmode->height);

        /* Set blend mode to none for solid colors */
        SDL_SetRenderDrawBlendMode(gfx->renderer, SDL_BLENDMODE_NONE);
    }

    gfx->mode = mode;

    /* Clear screen to black and present */
    SDL_SetRenderDrawColor(gfx->renderer, 0, 0, 0, 255);
    SDL_RenderClear(gfx->renderer);
    SDL_RenderPresent(gfx->renderer);

    return 0;
}

int graphics_get_mode(Graphics *gfx) {
    return gfx ? gfx->mode : -1;
}

void graphics_plot(Graphics *gfx, int x, int y) {
    if (!gfx || !gfx->renderer) return;

    /* Map color to palette register or use fallback palette */
    SDL_Color col;
    if (gfx->color >= 0 && gfx->color < 5) {
        col = gfx->palette[gfx->color];
    } else {
        /* Fallback to old palette for colors beyond registers */
        col = ATARI_PALETTE[gfx->color % NUM_PALETTE_COLORS];
    }
    SDL_SetRenderDrawColor(gfx->renderer, col.r, col.g, col.b, col.a);

    /* Draw point */
    SDL_RenderDrawPoint(gfx->renderer, x, y);

    /* Update pen position */
    gfx->pen_x = x;
    gfx->pen_y = y;
}

void graphics_drawto(Graphics *gfx, int x, int y) {
    if (!gfx || !gfx->renderer) return;

    /* Map color to palette register or use fallback palette */
    SDL_Color col;
    if (gfx->color >= 0 && gfx->color < 5) {
        col = gfx->palette[gfx->color];
    } else {
        /* Fallback to old palette for colors beyond registers */
        col = ATARI_PALETTE[gfx->color % NUM_PALETTE_COLORS];
    }
    SDL_SetRenderDrawColor(gfx->renderer, col.r, col.g, col.b, col.a);

    /* Draw line from current pen position to new position */
    SDL_RenderDrawLine(gfx->renderer, gfx->pen_x, gfx->pen_y, x, y);

    /* Update pen position */
    gfx->pen_x = x;
    gfx->pen_y = y;
}

void graphics_clear(Graphics *gfx) {
    if (!gfx || !gfx->renderer) return;

    SDL_SetRenderDrawColor(gfx->renderer, 0, 0, 0, 255);
    SDL_RenderClear(gfx->renderer);
}

void graphics_set_color(Graphics *gfx, int color) {
    if (!gfx) return;
    gfx->color = color % NUM_PALETTE_COLORS;
}

int graphics_get_color(Graphics *gfx) {
    return gfx ? gfx->color : 0;
}

void graphics_set_palette_color(Graphics *gfx, int register_num, int hue, int luminance) {
    if (!gfx) return;
    if (register_num < 0 || register_num > 4) return;

    /* Clamp values to valid ranges */
    hue = hue < 0 ? 0 : (hue > 15 ? 15 : hue);
    luminance = luminance < 0 ? 0 : (luminance > 15 ? 15 : luminance);

    /* Convert and store in palette */
    gfx->palette[register_num] = atari_to_rgb(hue, luminance);
}

void graphics_update_palette(Graphics *gfx, Memory *mem) {
    if (!gfx || !mem) return;

    /* Read color register values from memory (addresses 708-712) */
    for (int i = 0; i < 5; i++) {
        int color_byte = memory_peek(mem, 708 + i);

        /* Extract hue (high nibble) and luminance (low nibble / 2) */
        int hue = (color_byte >> 4) & 0xF;
        int lum = (color_byte >> 1) & 0xF;

        /* Update palette */
        gfx->palette[i] = atari_to_rgb(hue, lum);
    }
}

void graphics_position(Graphics *gfx, int x, int y) {
    if (!gfx) return;
    gfx->pen_x = x;
    gfx->pen_y = y;
}

int graphics_locate_x(Graphics *gfx) {
    return gfx ? gfx->pen_x : 0;
}

int graphics_locate_y(Graphics *gfx) {
    return gfx ? gfx->pen_y : 0;
}

void graphics_present(Graphics *gfx) {
    if (!gfx || !gfx->renderer) return;
    SDL_RenderPresent(gfx->renderer);
}

int graphics_should_quit(Graphics *gfx) {
    return gfx ? gfx->quit : 1;
}

void graphics_poll_events(Graphics *gfx) {
    if (!gfx) return;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            gfx->quit = 1;
        }
    }
}
