#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <SDL2/SDL.h>
#include "interpreter.h"

/* Load a BASIC program from a file */
static int load_program(Interpreter *interp, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "ERROR: Cannot open file '%s'\n", filename);
        return 1;
    }

    char line[1024];
    int line_count = 0;

    while (fgets(line, sizeof(line), fp)) {
        /* Remove trailing newline */
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len--;
        }

        /* Skip empty lines */
        if (len == 0) continue;

        /* Skip lines that are only whitespace */
        int all_space = 1;
        for (size_t i = 0; i < len; i++) {
            if (!isspace(line[i])) {
                all_space = 0;
                break;
            }
        }
        if (all_space) continue;

        /* Parse line number */
        char *p = line;
        while (*p && isspace(*p)) p++;

        if (!isdigit(*p)) {
            fprintf(stderr, "WARNING: Line without number: %s\n", line);
            continue;
        }

        int line_num = atoi(p);
        while (*p && isdigit(*p)) p++;
        while (*p && isspace(*p)) p++;

        /* Add line to program */
        interpreter_add_line(interp, line_num, p);
        line_count++;
    }

    fclose(fp);
    printf("Loaded %d lines\n", line_count);
    return 0;
}

/* Interactive REPL mode */
static void interactive_mode(Interpreter *interp) {
    char input[1024];

    printf("Type LIST, RUN, NEW, or BYE\n");
    printf("Enter program lines with line numbers\n");
    printf("Enter commands without line numbers for immediate execution\n\n");

    while (1) {
        printf("READY\n");

        if (!fgets(input, sizeof(input), stdin)) {
            break;  /* EOF */
        }

        /* Remove trailing newline */
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
            len--;
        }

        /* Skip empty lines */
        if (len == 0) continue;

        /* Trim leading whitespace */
        char *p = input;
        while (*p && isspace(*p)) p++;

        /* Skip if only whitespace */
        if (*p == '\0') continue;

        /* Check for special commands */
        if (strncasecmp(p, "BYE", 3) == 0 || strncasecmp(p, "EXIT", 4) == 0) {
            printf("BYE\n");
            break;
        }

        if (strncasecmp(p, "LIST", 4) == 0) {
            interpreter_list_program(interp);
            continue;
        }

        if (strncasecmp(p, "RUN", 3) == 0) {
            interpreter_run(interp);
            if (interpreter_has_error(interp)) {
                fprintf(stderr, "ERROR- %s\n", interpreter_get_error(interp));
            }
            continue;
        }

        if (strncasecmp(p, "NEW", 3) == 0) {
            interpreter_clear_program(interp);
            printf("NEW PROGRAM\n");
            continue;
        }

        /* Check if line starts with a number (program line) */
        if (isdigit(*p)) {
            int line_num = atoi(p);
            while (*p && isdigit(*p)) p++;
            while (*p && isspace(*p)) p++;

            /* If only number, delete the line */
            if (*p == '\0') {
                interpreter_delete_line(interp, line_num);
            } else {
                /* Add or replace line */
                interpreter_add_line(interp, line_num, p);
            }
        } else {
            /* Immediate mode - execute the line directly */
            interpreter_execute_line(interp, p);
            if (interpreter_has_error(interp)) {
                fprintf(stderr, "ERROR- %s\n", interpreter_get_error(interp));
            }
        }
    }
}

int main(int argc, char **argv) {
    printf("Atari BASIC Interpreter\n");
    printf("Version 0.2\n\n");

    /* Create interpreter */
    Interpreter *interp = interpreter_create();
    if (!interp) {
        fprintf(stderr, "ERROR: Failed to create interpreter\n");
        return 1;
    }

    /* Interactive mode or file mode */
    if (argc < 2) {
        /* Interactive mode */
        interactive_mode(interp);
    } else {
        /* Load and run program from file */
        printf("Loading: %s\n", argv[1]);
        if (load_program(interp, argv[1]) != 0) {
            interpreter_free(interp);
            return 1;
        }

        printf("\nRunning program...\n");
        printf("----------------------------------------\n");
        interpreter_run(interp);
        printf("----------------------------------------\n");

        if (interpreter_has_error(interp)) {
            fprintf(stderr, "\nERROR- %s\n", interpreter_get_error(interp));
            interpreter_free(interp);
            return 1;
        }

        printf("\nProgram completed successfully.\n");

        /* If graphics window is open, keep it open until user closes it */
        if (interp->gfx && graphics_get_mode(interp->gfx) > 0) {
            printf("Graphics window is open. Close window to exit.\n");
            while (!graphics_should_quit(interp->gfx)) {
                graphics_poll_events(interp->gfx);
                SDL_Delay(16);  /* ~60 FPS */
            }
        }
    }

    /* Clean up */
    interpreter_free(interp);
    return 0;
}
