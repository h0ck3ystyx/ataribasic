#include "variables.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define HASH_TABLE_SIZE 256

typedef enum {
    VAR_NUMBER,
    VAR_STRING,
    VAR_ARRAY,
    VAR_STRING_ARRAY
} VarType;

typedef struct {
    int size;           /* Total number of elements */
    union {
        double *numbers;
        char **strings;
    } data;
} Array;

typedef struct Variable {
    char *name;
    VarType type;
    union {
        double number;
        char *string;
        Array array;
    } value;
    struct Variable *next;  /* For hash collision chaining */
} Variable;

struct Variables {
    Variable *table[HASH_TABLE_SIZE];
};

/* Simple hash function */
static unsigned int hash(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;  /* hash * 33 + c */
    }
    return hash % HASH_TABLE_SIZE;
}

Variables *variables_create() {
    Variables *vars = malloc(sizeof(Variables));
    if (!vars) return NULL;

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        vars->table[i] = NULL;
    }

    return vars;
}

void variables_free(Variables *vars) {
    if (!vars) return;

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        Variable *var = vars->table[i];
        while (var) {
            Variable *next = var->next;
            free(var->name);
            if (var->type == VAR_STRING && var->value.string) {
                free(var->value.string);
            } else if (var->type == VAR_ARRAY && var->value.array.data.numbers) {
                free(var->value.array.data.numbers);
            } else if (var->type == VAR_STRING_ARRAY && var->value.array.data.strings) {
                for (int j = 0; j < var->value.array.size; j++) {
                    if (var->value.array.data.strings[j]) {
                        free(var->value.array.data.strings[j]);
                    }
                }
                free(var->value.array.data.strings);
            }
            free(var);
            var = next;
        }
    }

    free(vars);
}

void variables_set_number(Variables *vars, const char *name, double value) {
    if (!vars || !name) return;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    /* Check if variable exists */
    while (var) {
        if (strcmp(var->name, name) == 0) {
            /* Variable exists - update it */
            if (var->type == VAR_STRING && var->value.string) {
                free(var->value.string);
            }
            var->type = VAR_NUMBER;
            var->value.number = value;
            return;
        }
        var = var->next;
    }

    /* Variable doesn't exist - create it */
    var = malloc(sizeof(Variable));
    if (!var) return;

    var->name = strdup(name);
    var->type = VAR_NUMBER;
    var->value.number = value;
    var->next = vars->table[idx];
    vars->table[idx] = var;
}

void variables_set_string(Variables *vars, const char *name, const char *value) {
    if (!vars || !name) return;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    /* Check if variable exists */
    while (var) {
        if (strcmp(var->name, name) == 0) {
            /* Variable exists - update it */
            if (var->type == VAR_STRING && var->value.string) {
                free(var->value.string);
            }
            var->type = VAR_STRING;
            var->value.string = value ? strdup(value) : strdup("");
            return;
        }
        var = var->next;
    }

    /* Variable doesn't exist - create it */
    var = malloc(sizeof(Variable));
    if (!var) return;

    var->name = strdup(name);
    var->type = VAR_STRING;
    var->value.string = value ? strdup(value) : strdup("");
    var->next = vars->table[idx];
    vars->table[idx] = var;
}

double variables_get_number(Variables *vars, const char *name) {
    if (!vars || !name) return 0.0;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            if (var->type == VAR_NUMBER) {
                return var->value.number;
            }
            return 0.0;  /* Type mismatch */
        }
        var = var->next;
    }

    return 0.0;  /* Variable not found - BASIC returns 0 for uninitialized variables */
}

const char *variables_get_string(Variables *vars, const char *name) {
    if (!vars || !name) return "";

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            if (var->type == VAR_STRING) {
                return var->value.string;
            }
            return "";  /* Type mismatch */
        }
        var = var->next;
    }

    return "";  /* Variable not found - BASIC returns empty string */
}

int variables_exists(Variables *vars, const char *name) {
    if (!vars || !name) return 0;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            return 1;
        }
        var = var->next;
    }

    return 0;
}

/* Create a numeric array */
void variables_dim_array(Variables *vars, const char *name, int size) {
    if (!vars || !name || size < 0) return;

    /* In Atari BASIC, DIM A(10) creates indices 0-10, so size+1 elements */
    int num_elements = size + 1;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    /* Check if variable already exists */
    while (var) {
        if (strcmp(var->name, name) == 0) {
            /* Free old data if it exists */
            if (var->type == VAR_ARRAY && var->value.array.data.numbers) {
                free(var->value.array.data.numbers);
            } else if (var->type == VAR_STRING_ARRAY && var->value.array.data.strings) {
                for (int i = 0; i < var->value.array.size; i++) {
                    if (var->value.array.data.strings[i]) {
                        free(var->value.array.data.strings[i]);
                    }
                }
                free(var->value.array.data.strings);
            }

            /* Set up array */
            var->type = VAR_ARRAY;
            var->value.array.size = num_elements;
            var->value.array.data.numbers = calloc(num_elements, sizeof(double));
            return;
        }
        var = var->next;
    }

    /* Create new variable */
    Variable *new_var = malloc(sizeof(Variable));
    if (!new_var) return;

    new_var->name = strdup(name);
    new_var->type = VAR_ARRAY;
    new_var->value.array.size = num_elements;
    new_var->value.array.data.numbers = calloc(num_elements, sizeof(double));
    new_var->next = vars->table[idx];
    vars->table[idx] = new_var;
}

/* Create a string array */
void variables_dim_string_array(Variables *vars, const char *name, int size) {
    if (!vars || !name || size < 0) return;

    int num_elements = size + 1;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            if (var->type == VAR_ARRAY && var->value.array.data.numbers) {
                free(var->value.array.data.numbers);
            } else if (var->type == VAR_STRING_ARRAY && var->value.array.data.strings) {
                for (int i = 0; i < var->value.array.size; i++) {
                    if (var->value.array.data.strings[i]) {
                        free(var->value.array.data.strings[i]);
                    }
                }
                free(var->value.array.data.strings);
            }

            var->type = VAR_STRING_ARRAY;
            var->value.array.size = num_elements;
            var->value.array.data.strings = calloc(num_elements, sizeof(char*));
            return;
        }
        var = var->next;
    }

    Variable *new_var = malloc(sizeof(Variable));
    if (!new_var) return;

    new_var->name = strdup(name);
    new_var->type = VAR_STRING_ARRAY;
    new_var->value.array.size = num_elements;
    new_var->value.array.data.strings = calloc(num_elements, sizeof(char*));
    new_var->next = vars->table[idx];
    vars->table[idx] = new_var;
}

/* Set array element */
void variables_set_array_element(Variables *vars, const char *name, int index, double value) {
    if (!vars || !name) return;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            if (var->type == VAR_ARRAY && index >= 0 && index < var->value.array.size) {
                var->value.array.data.numbers[index] = value;
            }
            return;
        }
        var = var->next;
    }
}

/* Get array element */
double variables_get_array_element(Variables *vars, const char *name, int index) {
    if (!vars || !name) return 0.0;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            if (var->type == VAR_ARRAY && index >= 0 && index < var->value.array.size) {
                return var->value.array.data.numbers[index];
            }
            return 0.0;
        }
        var = var->next;
    }

    return 0.0;
}

/* Set string array element */
void variables_set_string_array_element(Variables *vars, const char *name, int index, const char *value) {
    if (!vars || !name || !value) return;

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            if (var->type == VAR_STRING_ARRAY && index >= 0 && index < var->value.array.size) {
                if (var->value.array.data.strings[index]) {
                    free(var->value.array.data.strings[index]);
                }
                var->value.array.data.strings[index] = strdup(value);
            }
            return;
        }
        var = var->next;
    }
}

/* Get string array element */
const char *variables_get_string_array_element(Variables *vars, const char *name, int index) {
    if (!vars || !name) return "";

    unsigned int idx = hash(name);
    Variable *var = vars->table[idx];

    while (var) {
        if (strcmp(var->name, name) == 0) {
            if (var->type == VAR_STRING_ARRAY && index >= 0 && index < var->value.array.size) {
                if (var->value.array.data.strings[index]) {
                    return var->value.array.data.strings[index];
                }
            }
            return "";
        }
        var = var->next;
    }

    return "";
}
