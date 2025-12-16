#include "interpreter.h"
#include "expr.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

/* Macro to check for expression evaluation errors */
#define CHECK_EXPR_ERROR(result, interp) \
    do { \
        if ((result).type == EXPR_ERROR) { \
            interpreter_set_error((interp), (result).error_msg); \
            expr_result_free(&(result)); \
            return; \
        } \
    } while (0)

/* Create interpreter */
Interpreter *interpreter_create() {
    Interpreter *interp = malloc(sizeof(Interpreter));
    if (!interp) return NULL;

    interp->program = NULL;
    interp->vars = variables_create();
    interp->gfx = graphics_create();
    interp->mem = memory_create();
    interp->audio = audio_create();
    interp->current_line = NULL;
    interp->running = 0;
    interp->error = 0;
    interp->error_msg[0] = '\0';
    interp->call_stack_top = 0;
    interp->for_stack_top = 0;

    /* Link memory to graphics for special addresses */
    if (interp->mem && interp->gfx) {
        memory_set_graphics(interp->mem, interp->gfx);
    }

    /* Link memory to audio for sound registers */
    if (interp->mem && interp->audio) {
        memory_set_audio(interp->mem, interp->audio);
    }

    return interp;
}

/* Free interpreter */
void interpreter_free(Interpreter *interp) {
    if (!interp) return;

    /* Free program lines */
    ProgramLine *line = interp->program;
    while (line) {
        ProgramLine *next = line->next;
        tokens_free(line->tokens, line->token_count);
        free(line);
        line = next;
    }

    variables_free(interp->vars);
    graphics_free(interp->gfx);
    memory_free(interp->mem);
    audio_free(interp->audio);
    free(interp);
}

/* Add a line to the program (sorted by line number) */
void interpreter_add_line(Interpreter *interp, int line_number, const char *line_text) {
    if (!interp || !line_text) return;

    /* Tokenize the line (skip the line number) */
    size_t count;
    Token *tokens = lexer_tokenize_all(line_text, &count);

    /* Create new line */
    ProgramLine *new_line = malloc(sizeof(ProgramLine));
    new_line->line_number = line_number;
    new_line->tokens = tokens;
    new_line->token_count = count;
    new_line->next = NULL;

    /* Insert in sorted order */
    if (!interp->program || interp->program->line_number > line_number) {
        /* Insert at beginning */
        new_line->next = interp->program;
        interp->program = new_line;
    } else {
        /* Find insertion point */
        ProgramLine *prev = NULL;
        ProgramLine *curr = interp->program;

        while (curr && curr->line_number < line_number) {
            prev = curr;
            curr = curr->next;
        }

        if (curr && curr->line_number == line_number) {
            /* Replace existing line */
            new_line->next = curr->next;
            if (prev) {
                prev->next = new_line;
            } else {
                interp->program = new_line;
            }
            tokens_free(curr->tokens, curr->token_count);
            free(curr);
        } else {
            /* Insert new line */
            new_line->next = curr;
            if (prev) {
                prev->next = new_line;
            }
        }
    }
}

/* Delete a line from the program */
void interpreter_delete_line(Interpreter *interp, int line_number) {
    if (!interp) return;

    ProgramLine *prev = NULL;
    ProgramLine *curr = interp->program;

    while (curr) {
        if (curr->line_number == line_number) {
            if (prev) {
                prev->next = curr->next;
            } else {
                interp->program = curr->next;
            }
            tokens_free(curr->tokens, curr->token_count);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

/* Clear the entire program */
void interpreter_clear_program(Interpreter *interp) {
    if (!interp) return;

    ProgramLine *line = interp->program;
    while (line) {
        ProgramLine *next = line->next;
        tokens_free(line->tokens, line->token_count);
        free(line);
        line = next;
    }
    interp->program = NULL;
}

/* List the program */
void interpreter_list_program(Interpreter *interp) {
    if (!interp) return;

    ProgramLine *line = interp->program;
    while (line) {
        printf("%d ", line->line_number);
        for (size_t i = 0; i < line->token_count; i++) {
            Token *tok = &line->tokens[i];
            switch (tok->type) {
                case TOKEN_NUMBER:
                    printf("%g ", tok->value.number);
                    break;
                case TOKEN_STRING:
                    printf("\"%s\" ", tok->value.string);
                    break;
                case TOKEN_IDENTIFIER:
                    printf("%s ", tok->value.string);
                    break;
                default:
                    printf("%s ", token_type_name(tok->type));
                    break;
            }
        }
        printf("\n");
        line = line->next;
    }
}

/* Find a line by number */
ProgramLine *interpreter_find_line(Interpreter *interp, int line_number) {
    if (!interp) return NULL;

    ProgramLine *line = interp->program;
    while (line) {
        if (line->line_number == line_number) {
            return line;
        }
        line = line->next;
    }
    return NULL;
}

/* Execute a single statement (helper) */
static void execute_statement(Interpreter *interp, Token *tokens, size_t count, size_t *pos) {
    if (*pos >= count || !tokens) return;

    Token *tok = &tokens[*pos];

    /* PRINT statement */
    if (tok->type == TOKEN_PRINT) {
        (*pos)++;

        /* Print items separated by commas or semicolons */
        while (*pos < count && tokens[*pos].type != TOKEN_EOF &&
               tokens[*pos].type != TOKEN_COLON) {

            /* Evaluate expression */
            ExprResult result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
            CHECK_EXPR_ERROR(result, interp);

            /* Print result */
            if (result.type == EXPR_NUMBER) {
                printf(" %g ", result.value.number);
            } else if (result.type == EXPR_STRING) {
                printf("%s", result.value.string);
            }
            expr_result_free(&result);

            /* Check for separator */
            if (*pos < count && (tokens[*pos].type == TOKEN_COMMA ||
                                 tokens[*pos].type == TOKEN_SEMICOLON)) {
                (*pos)++;
            } else {
                break;
            }
        }

        /* Print newline unless line ends with semicolon */
        if (*pos == 0 || (tokens[*pos - 1].type != TOKEN_SEMICOLON)) {
            printf("\n");
        }
        return;
    }

    /* LET statement (LET is optional in Atari BASIC) */
    if (tok->type == TOKEN_LET) {
        (*pos)++;
        tok = &tokens[*pos];
    }

    /* Variable assignment (A=expr or LET A=expr or A(index)=expr) */
    if (tok->type == TOKEN_IDENTIFIER) {
        char var_name[256];
        strncpy(var_name, tok->value.string, sizeof(var_name) - 1);
        var_name[sizeof(var_name) - 1] = '\0';
        (*pos)++;

        /* Check for array indexing */
        int is_array = 0;
        int array_index = 0;
        if (*pos < count && tokens[*pos].type == TOKEN_LPAREN) {
            is_array = 1;
            (*pos)++;

            /* Evaluate index expression */
            ExprResult index_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
            CHECK_EXPR_ERROR(index_result, interp);
            array_index = (int)index_result.value.number;
            expr_result_free(&index_result);

            /* Expect closing parenthesis */
            if (*pos < count && tokens[*pos].type == TOKEN_RPAREN) {
                (*pos)++;
            }
        }

        if (*pos < count && tokens[*pos].type == TOKEN_EQUALS) {
            (*pos)++;

            /* Evaluate expression */
            ExprResult result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
            CHECK_EXPR_ERROR(result, interp);

            /* Assign to variable or array element */
            if (is_array) {
                if (result.type == EXPR_NUMBER) {
                    variables_set_array_element(interp->vars, var_name, array_index, result.value.number);
                } else if (result.type == EXPR_STRING) {
                    variables_set_string_array_element(interp->vars, var_name, array_index, result.value.string);
                }
            } else {
                if (result.type == EXPR_NUMBER) {
                    variables_set_number(interp->vars, var_name, result.value.number);
                } else if (result.type == EXPR_STRING) {
                    variables_set_string(interp->vars, var_name, result.value.string);
                }
            }

            expr_result_free(&result);
        }
        return;
    }

    /* END statement */
    if (tok->type == TOKEN_END) {
        interp->running = 0;
        (*pos)++;
        return;
    }

    /* GOTO statement */
    if (tok->type == TOKEN_GOTO) {
        (*pos)++;
        if (*pos < count && tokens[*pos].type == TOKEN_NUMBER) {
            int target_line = (int)tokens[*pos].value.number;
            ProgramLine *target = interpreter_find_line(interp, target_line);
            if (target) {
                interp->current_line = target;
            } else {
                interpreter_set_error(interp, "UNDEF'D STATEMENT");
            }
            (*pos)++;
        }
        return;
    }

    /* GOSUB statement */
    if (tok->type == TOKEN_GOSUB) {
        (*pos)++;
        if (*pos < count && tokens[*pos].type == TOKEN_NUMBER) {
            int target_line = (int)tokens[*pos].value.number;
            ProgramLine *target = interpreter_find_line(interp, target_line);
            if (!target) {
                interpreter_set_error(interp, "UNDEF'D STATEMENT");
                (*pos)++;
                return;
            }

            /* Push NEXT line (after GOSUB) onto call stack, not current line */
            if (interp->call_stack_top >= 100) {
                interpreter_set_error(interp, "GOSUB STACK OVERFLOW");
                (*pos)++;
                return;
            }

            /* Save the line to return to (next line after GOSUB) */
            if (interp->current_line->next) {
                interp->call_stack[interp->call_stack_top] = interp->current_line->next;
            } else {
                interp->call_stack[interp->call_stack_top] = NULL;  /* Will end program */
            }
            interp->call_stack_top++;

            /* Jump to subroutine */
            interp->current_line = target;
            (*pos)++;
        }
        return;
    }

    /* RETURN statement */
    if (tok->type == TOKEN_RETURN) {
        (*pos)++;

        /* Pop from call stack */
        if (interp->call_stack_top <= 0) {
            interpreter_set_error(interp, "RETURN WITHOUT GOSUB");
            return;
        }

        interp->call_stack_top--;
        /* Return to line after GOSUB */
        interp->current_line = interp->call_stack[interp->call_stack_top];

        /* If NULL, end program */
        if (!interp->current_line) {
            interp->running = 0;
        }

        return;
    }

    /* DIM statement */
    if (tok->type == TOKEN_DIM) {
        (*pos)++;

        /* Read variable name and dimensions */
        while (*pos < count) {
            if (tokens[*pos].type == TOKEN_IDENTIFIER) {
                char var_name[256];
                strncpy(var_name, tokens[*pos].value.string, sizeof(var_name) - 1);
                var_name[sizeof(var_name) - 1] = '\0';
                (*pos)++;

                /* Expect opening parenthesis */
                if (*pos < count && tokens[*pos].type == TOKEN_LPAREN) {
                    (*pos)++;

                    /* Evaluate dimension expression */
                    ExprResult dim_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
                    CHECK_EXPR_ERROR(dim_result, interp);
                    int dim_size = (int)dim_result.value.number;
                    expr_result_free(&dim_result);

                    /* Validate array size */
                    if (dim_size < 0) {
                        interpreter_set_error(interp, "NEGATIVE ARRAY SIZE");
                        return;
                    }

                    /* Create array */
                    size_t name_len = strlen(var_name);
                    if (name_len > 0 && var_name[name_len - 1] == '$') {
                        variables_dim_string_array(interp->vars, var_name, dim_size);
                    } else {
                        variables_dim_array(interp->vars, var_name, dim_size);
                    }

                    /* Expect closing parenthesis */
                    if (*pos < count && tokens[*pos].type == TOKEN_RPAREN) {
                        (*pos)++;
                    }

                    /* Check for comma (multiple arrays) */
                    if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
                        (*pos)++;
                        continue;
                    }
                }
            }

            /* End of DIM statement */
            break;
        }

        return;
    }

    /* GRAPHICS statement */
    if (tok->type == TOKEN_GRAPHICS) {
        (*pos)++;

        /* Evaluate mode expression */
        ExprResult mode_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        CHECK_EXPR_ERROR(mode_result, interp);
        int mode = (int)mode_result.value.number;
        expr_result_free(&mode_result);

        /* Validate graphics mode (0-8 for Atari BASIC) */
        if (mode < 0 || mode > 8) {
            interpreter_set_error(interp, "INVALID GRAPHICS MODE");
            return;
        }

        /* Set graphics mode */
        if (interp->gfx) {
            graphics_set_mode(interp->gfx, mode);
        }

        return;
    }

    /* PLOT statement */
    if (tok->type == TOKEN_PLOT) {
        (*pos)++;

        /* Evaluate X coordinate */
        ExprResult x_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int x = (int)x_result.value.number;
        expr_result_free(&x_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate Y coordinate */
        ExprResult y_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int y = (int)y_result.value.number;
        expr_result_free(&y_result);

        /* Plot point */
        if (interp->gfx) {
            graphics_plot(interp->gfx, x, y);
        }

        return;
    }

    /* DRAWTO statement */
    if (tok->type == TOKEN_DRAWTO) {
        (*pos)++;

        /* Evaluate X coordinate */
        ExprResult x_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int x = (int)x_result.value.number;
        expr_result_free(&x_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate Y coordinate */
        ExprResult y_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int y = (int)y_result.value.number;
        expr_result_free(&y_result);

        /* Draw line */
        if (interp->gfx) {
            graphics_drawto(interp->gfx, x, y);
        }

        return;
    }

    /* COLOR statement */
    if (tok->type == TOKEN_COLOR) {
        (*pos)++;

        /* Evaluate color value */
        ExprResult color_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int color = (int)color_result.value.number;
        expr_result_free(&color_result);

        /* Set color */
        if (interp->gfx) {
            graphics_set_color(interp->gfx, color);
        }

        return;
    }

    /* POSITION statement */
    if (tok->type == TOKEN_POSITION) {
        (*pos)++;

        /* Evaluate X coordinate */
        ExprResult x_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int x = (int)x_result.value.number;
        expr_result_free(&x_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate Y coordinate */
        ExprResult y_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int y = (int)y_result.value.number;
        expr_result_free(&y_result);

        /* Set position */
        if (interp->gfx) {
            graphics_position(interp->gfx, x, y);
        }

        return;
    }

    /* SLEEP statement */
    if (tok->type == TOKEN_SLEEP) {
        (*pos)++;

        /* Evaluate duration in milliseconds */
        ExprResult duration_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int duration_ms = (int)duration_result.value.number;
        expr_result_free(&duration_result);

        /* Sleep for specified duration */
        if (duration_ms > 0) {
            SDL_Delay(duration_ms);
        }

        return;
    }

    /* POKE statement */
    if (tok->type == TOKEN_POKE) {
        (*pos)++;

        /* Evaluate address */
        ExprResult addr_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int addr = (int)addr_result.value.number;
        expr_result_free(&addr_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate value */
        ExprResult val_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int value = (int)val_result.value.number;
        expr_result_free(&val_result);

        /* POKE to memory */
        if (interp->mem) {
            memory_poke(interp->mem, addr, value);
        }

        return;
    }

    /* SETCOLOR statement */
    if (tok->type == TOKEN_SETCOLOR) {
        (*pos)++;

        /* Evaluate register (0-4) */
        ExprResult reg_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int reg = (int)reg_result.value.number;
        expr_result_free(&reg_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate hue (0-15) */
        ExprResult hue_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int hue = (int)hue_result.value.number;
        expr_result_free(&hue_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate luminance (0-15) */
        ExprResult lum_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int lum = (int)lum_result.value.number;
        expr_result_free(&lum_result);

        /* Clamp values to valid ranges */
        reg = reg < 0 ? 0 : (reg > 4 ? 4 : reg);
        hue = hue < 0 ? 0 : (hue > 15 ? 15 : hue);
        lum = lum < 0 ? 0 : (lum > 15 ? 15 : lum);

        /* Combine hue and luminance into Atari color byte */
        /* Atari format: high nibble = hue, low nibble = luminance (even values only) */
        int color_byte = (hue << 4) | (lum << 1);

        /* Write to color register memory location (708 + register) */
        if (interp->mem) {
            memory_poke(interp->mem, 708 + reg, color_byte);
        }

        /* Update graphics system if available */
        if (interp->gfx) {
            graphics_update_palette(interp->gfx, interp->mem);
        }

        return;
    }

    /* SOUND statement */
    if (tok->type == TOKEN_SOUND) {
        (*pos)++;

        /* Evaluate voice/channel (0-3) */
        ExprResult voice_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        CHECK_EXPR_ERROR(voice_result, interp);
        int voice = (int)voice_result.value.number;
        expr_result_free(&voice_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate pitch (0-255) */
        ExprResult pitch_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        CHECK_EXPR_ERROR(pitch_result, interp);
        int pitch = (int)pitch_result.value.number;
        expr_result_free(&pitch_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate distortion (0-15) */
        ExprResult dist_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        CHECK_EXPR_ERROR(dist_result, interp);
        int distortion = (int)dist_result.value.number;
        expr_result_free(&dist_result);

        /* Expect comma */
        if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
            (*pos)++;
        }

        /* Evaluate volume (0-15) */
        ExprResult vol_result = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        CHECK_EXPR_ERROR(vol_result, interp);
        int volume = (int)vol_result.value.number;
        expr_result_free(&vol_result);

        /* Validate SOUND parameters */
        if (voice < 0 || voice > 3) {
            interpreter_set_error(interp, "INVALID SOUND CHANNEL");
            return;
        }
        if (pitch < 0 || pitch > 255) {
            interpreter_set_error(interp, "INVALID SOUND PITCH");
            return;
        }
        if (distortion < 0 || distortion > 15) {
            interpreter_set_error(interp, "INVALID SOUND DISTORTION");
            return;
        }
        if (volume < 0 || volume > 15) {
            interpreter_set_error(interp, "INVALID SOUND VOLUME");
            return;
        }

        /* Play sound */
        if (interp->audio) {
            audio_sound(interp->audio, voice, pitch, distortion, volume);
        }

        return;
    }

    /* INPUT statement */
    if (tok->type == TOKEN_INPUT) {
        (*pos)++;

        /* Check for optional prompt string */
        char prompt[256] = "";
        if (*pos < count && tokens[*pos].type == TOKEN_STRING) {
            strncpy(prompt, tokens[*pos].value.string, sizeof(prompt) - 1);
            (*pos)++;

            /* Skip optional semicolon after prompt */
            if (*pos < count && tokens[*pos].type == TOKEN_SEMICOLON) {
                (*pos)++;
            }
        }

        /* Read variable list */
        while (*pos < count) {
            Token *var_tok = &tokens[*pos];

            /* Check for variable name */
            if (var_tok->type == TOKEN_IDENTIFIER) {
                char var_name[256];
                strncpy(var_name, var_tok->value.string, sizeof(var_name) - 1);
                var_name[sizeof(var_name) - 1] = '\0';

                /* Print prompt if provided */
                if (strlen(prompt) > 0) {
                    printf("%s", prompt);
                    prompt[0] = '\0';  /* Only print once */
                } else {
                    printf("? ");
                }
                fflush(stdout);

                /* Read input */
                char input[256];
                if (fgets(input, sizeof(input), stdin)) {
                    /* Remove trailing newline */
                    size_t len = strlen(input);
                    if (len > 0 && input[len - 1] == '\n') {
                        input[len - 1] = '\0';
                    }

                    /* Check if it's a string variable (ends with $) */
                    size_t name_len = strlen(var_name);
                    if (name_len > 0 && var_name[name_len - 1] == '$') {
                        /* String variable */
                        variables_set_string(interp->vars, var_name, input);
                    } else {
                        /* Numeric variable - try to parse */
                        char *endptr;
                        double value = strtod(input, &endptr);

                        /* If parsing failed, set to 0 */
                        if (endptr == input) {
                            value = 0.0;
                        }

                        variables_set_number(interp->vars, var_name, value);
                    }
                }

                (*pos)++;

                /* Check for comma (multiple inputs) */
                if (*pos < count && tokens[*pos].type == TOKEN_COMMA) {
                    (*pos)++;
                    continue;
                }
            }

            /* End of variable list */
            break;
        }

        return;
    }

    /* IF/THEN statement */
    if (tok->type == TOKEN_IF) {
        (*pos)++;

        /* Evaluate condition */
        ExprResult cond = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        int condition_true = 0;

        if (cond.type == EXPR_NUMBER) {
            /* In BASIC, non-zero is true, zero is false */
            condition_true = (cond.value.number != 0);
        }
        expr_result_free(&cond);

        /* Expect THEN */
        if (*pos < count && tokens[*pos].type == TOKEN_THEN) {
            (*pos)++;
        }

        /* If condition is true, execute the rest of the line */
        if (condition_true) {
            /* Continue executing */
        } else {
            /* Skip to end of line */
            while (*pos < count && tokens[*pos].type != TOKEN_EOF &&
                   tokens[*pos].type != TOKEN_COLON) {
                (*pos)++;
            }
        }
        return;
    }

    /* FOR statement */
    if (tok->type == TOKEN_FOR) {
        (*pos)++;

        /* Get loop variable name */
        if (*pos >= count || tokens[*pos].type != TOKEN_IDENTIFIER) {
            interpreter_set_error(interp, "SYNTAX ERROR IN FOR");
            return;
        }
        char *var_name = tokens[*pos].value.string;
        (*pos)++;

        /* Expect = */
        if (*pos >= count || tokens[*pos].type != TOKEN_EQUALS) {
            interpreter_set_error(interp, "SYNTAX ERROR IN FOR");
            return;
        }
        (*pos)++;

        /* Evaluate initial value */
        ExprResult init_val = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        if (init_val.type != EXPR_NUMBER) {
            expr_result_free(&init_val);
            interpreter_set_error(interp, "TYPE MISMATCH");
            return;
        }
        variables_set_number(interp->vars, var_name, init_val.value.number);
        expr_result_free(&init_val);

        /* Expect TO */
        if (*pos >= count || tokens[*pos].type != TOKEN_TO) {
            interpreter_set_error(interp, "SYNTAX ERROR IN FOR");
            return;
        }
        (*pos)++;

        /* Evaluate limit */
        ExprResult limit_val = expr_eval(tokens, count, pos, interp->vars, interp->mem);
        if (limit_val.type != EXPR_NUMBER) {
            expr_result_free(&limit_val);
            interpreter_set_error(interp, "TYPE MISMATCH");
            return;
        }
        double limit = limit_val.value.number;
        expr_result_free(&limit_val);

        /* Check for STEP (optional, default is 1) */
        double step = 1.0;
        if (*pos < count && tokens[*pos].type == TOKEN_STEP) {
            (*pos)++;
            ExprResult step_val = expr_eval(tokens, count, pos, interp->vars, interp->mem);
            if (step_val.type != EXPR_NUMBER) {
                expr_result_free(&step_val);
                interpreter_set_error(interp, "TYPE MISMATCH");
                return;
            }
            step = step_val.value.number;
            expr_result_free(&step_val);
        }

        /* Push onto FOR stack */
        if (interp->for_stack_top >= 20) {
            interpreter_set_error(interp, "FOR STACK OVERFLOW");
            return;
        }

        /* Check that there's a next line */
        if (!interp->current_line->next) {
            interpreter_set_error(interp, "FOR WITHOUT NEXT");
            return;
        }

        ForLoop *loop = &interp->for_stack[interp->for_stack_top];
        strncpy(loop->var_name, var_name, sizeof(loop->var_name) - 1);
        loop->var_name[sizeof(loop->var_name) - 1] = '\0';
        loop->limit = limit;
        loop->step = step;
        /* Save the NEXT line, not the FOR line */
        loop->start_line = interp->current_line->next;
        loop->start_pos = 0;  /* Start from beginning of next line */
        interp->for_stack_top++;

        return;
    }

    /* NEXT statement */
    if (tok->type == TOKEN_NEXT) {
        (*pos)++;

        /* Get variable name (optional in some BASIC dialects, but we'll require it) */
        char *var_name = NULL;
        if (*pos < count && tokens[*pos].type == TOKEN_IDENTIFIER) {
            var_name = tokens[*pos].value.string;
            (*pos)++;
        }

        /* Check FOR stack */
        if (interp->for_stack_top <= 0) {
            interpreter_set_error(interp, "NEXT WITHOUT FOR");
            return;
        }

        ForLoop *loop = &interp->for_stack[interp->for_stack_top - 1];

        /* If variable name specified, verify it matches */
        if (var_name && strcmp(loop->var_name, var_name) != 0) {
            interpreter_set_error(interp, "NEXT VARIABLE MISMATCH");
            return;
        }

        /* Increment loop variable */
        double current = variables_get_number(interp->vars, loop->var_name);
        current += loop->step;
        variables_set_number(interp->vars, loop->var_name, current);

        /* Check if loop should continue */
        int continue_loop = 0;
        if (loop->step > 0) {
            continue_loop = (current <= loop->limit);
        } else {
            continue_loop = (current >= loop->limit);
        }

        if (continue_loop) {
            /* Jump back to start of loop */
            interp->current_line = loop->start_line;
        } else {
            /* Exit loop - pop from stack */
            interp->for_stack_top--;
        }

        return;
    }

    /* REM statement - ignore */
    if (tok->type == TOKEN_REM) {
        (*pos)++;
        /* Skip comment text */
        if (*pos < count && tokens[*pos].type == TOKEN_STRING) {
            (*pos)++;
        }
        return;
    }
}

/* Execute a line of code */
void interpreter_execute_line(Interpreter *interp, const char *line_text) {
    if (!interp || !line_text) return;

    size_t count;
    Token *tokens = lexer_tokenize_all(line_text, &count);

    size_t pos = 0;

    /* Execute all statements on the line (separated by colons) */
    while (pos < count && tokens[pos].type != TOKEN_EOF) {
        execute_statement(interp, tokens, count, &pos);

        /* Skip colon if present */
        if (pos < count && tokens[pos].type == TOKEN_COLON) {
            pos++;
        }
    }

    tokens_free(tokens, count);
}

/* Run the program */
void interpreter_run(Interpreter *interp) {
    if (!interp) return;

    /* Clear any previous errors */
    interpreter_clear_error(interp);

    interp->running = 1;
    interp->current_line = interp->program;

    while (interp->running && interp->current_line && !interp->error) {
        /* Poll SDL events to keep window responsive */
        if (interp->gfx) {
            graphics_poll_events(interp->gfx);
            if (graphics_should_quit(interp->gfx)) {
                interp->running = 0;
                break;
            }
        }

        ProgramLine *line = interp->current_line;
        size_t pos = 0;

        /* Execute all statements on the line */
        while (pos < line->token_count && line->tokens[pos].type != TOKEN_EOF) {
            execute_statement(interp, line->tokens, line->token_count, &pos);

            /* Stop execution if error occurred */
            if (interp->error) {
                break;
            }

            /* Skip colon if present */
            if (pos < line->token_count && line->tokens[pos].type == TOKEN_COLON) {
                pos++;
            }

            /* Check if GOTO changed current_line */
            if (interp->current_line != line) {
                break;
            }
        }

        /* Update graphics display after each line */
        if (interp->gfx && graphics_get_mode(interp->gfx) > 0) {
            graphics_present(interp->gfx);
        }

        /* Move to next line (if not changed by GOTO) */
        if (interp->current_line == line) {
            interp->current_line = line->next;
        }
    }

    interp->running = 0;
}

/* Error handling */
void interpreter_set_error(Interpreter *interp, const char *msg) {
    if (!interp) return;
    interp->error = 1;

    /* Include line number if available */
    if (interp->current_line && interp->current_line->line_number > 0) {
        snprintf(interp->error_msg, sizeof(interp->error_msg),
                 "%s AT LINE %d", msg, interp->current_line->line_number);
    } else {
        strncpy(interp->error_msg, msg, sizeof(interp->error_msg) - 1);
        interp->error_msg[sizeof(interp->error_msg) - 1] = '\0';
    }
}

const char *interpreter_get_error(Interpreter *interp) {
    if (!interp) return "";
    return interp->error_msg;
}

int interpreter_has_error(Interpreter *interp) {
    if (!interp) return 0;
    return interp->error;
}

void interpreter_clear_error(Interpreter *interp) {
    if (!interp) return;
    interp->error = 0;
    interp->error_msg[0] = '\0';
}
