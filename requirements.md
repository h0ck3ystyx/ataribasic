Create an interpreter for Atari BASIC that runs on modern macOS. It should accept the source file as the first argument and run it as the script. Your target for functionality is Atari BASIC (Revision A or later, based on the original Atari 8-bit Microsoft-derived BASIC) equivalency, and you should be as close to source code compatible with the original Atari BASIC interpreter as possible, including support for its unique graphics and sound commands.

Key Atari BASIC features to implement:
- Graphics commands: GRAPHICS n (support modes 0-11 standard, plus GTIA modes 9-11; optionally 12-15 if feasible), COLOR c, PLOT x,y, DRAWTO x,y, SETCOLOR register,hue,luminance, POSITION x,y.
- Sound command: SOUND voice,pitch,distortion,volume (4 voices, 0-3).
- Support common POKE/PEEK usages for colors (e.g., POKE 708-712), screen margins (POKE 82/83), cursor inhibit (POKE 752,1), etc.
- Other standard commands like LOCATE, PRINT #6, etc., for screen I/O.

Your code must compile and run on modern macOS using standard C compilers like clang or gcc. You can use modern C standards (e.g., C11 or later), including features like variable declarations anywhere in the code, standard library functions, and no restrictions on prototypes or scope.

To emulate Atari graphics and sound on macOS:
- Use the SDL2 library (Simple DirectMedia Layer) for creating a window, rendering pixels, handling graphics modes, plotting points/lines, and basic text rendering.
- Scale the Atari screen (e.g., 320x192 or 384x240 visible area) to a modern window size (e.g., 2x or 4x scale, fullscreen optional).
- Implement pixel-accurate emulation of Atari ANTIC/GTIA modes where possible: support text modes (0-2), low-res graphics (3-7), high-res (8), and GTIA modes (9-11).
- For colors: Use the Atari palette (256 colors with hue/luminance) and map to RGB in SDL.
- For sound: Use SDL_audio to play tones; emulate POKEY chip behavior for the 4 voices, including distortion and volume control.

Create a Makefile to build your application on macOS (link against SDL2; use pkg-config or brew-installed SDL2 if needed). Build and test your code iteratively until it works properly, including running classic Atari BASIC programs with graphics and sound.

Your code should also be portable to Linux if compiled there, but prioritize macOS compatibility and performance.

Retain the new BASIC command called SLEEP that accepts a number of ticks to sleep, so that SLEEP 60 would sleep for 1 second. On macOS, use high-resolution timing mechanisms like usleep or nanosleep for precise sleeps, with minimum resolutions down to milliseconds or better.

Make the code as performant as possible when executing scripts. Since there are no strict code size constraints on macOS, focus on efficiency, readability, and accurate emulation rather than minimizing size. Use dynamic allocation wherever practical, i.e., do not pre-allocate space for the file to be read in; read it in and allocate the lines dynamically as you go, etc.

Optionally, add interactive mode (REPL) if no file is provided, similar to original Atari BASIC. Handle errors gracefully like the original (e.g., ERROR- messages).
