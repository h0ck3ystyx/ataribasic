#ifndef VARIABLES_H
#define VARIABLES_H

/* Opaque variable storage structure */
typedef struct Variables Variables;

/* Create and destroy variable storage */
Variables *variables_create();
void variables_free(Variables *vars);

/* Set variable values */
void variables_set_number(Variables *vars, const char *name, double value);
void variables_set_string(Variables *vars, const char *name, const char *value);

/* Get variable values */
double variables_get_number(Variables *vars, const char *name);
const char *variables_get_string(Variables *vars, const char *name);

/* Check if variable exists */
int variables_exists(Variables *vars, const char *name);

/* Array management */
void variables_dim_array(Variables *vars, const char *name, int size);
void variables_dim_string_array(Variables *vars, const char *name, int size);
void variables_set_array_element(Variables *vars, const char *name, int index, double value);
double variables_get_array_element(Variables *vars, const char *name, int index);
void variables_set_string_array_element(Variables *vars, const char *name, int index, const char *value);
const char *variables_get_string_array_element(Variables *vars, const char *name, int index);

#endif /* VARIABLES_H */
