#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

/* Token types */
typedef enum {
    TOKEN_EOF,
    TOKEN_EOL,           /* End of line */
    TOKEN_NUMBER,        /* Numeric literal */
    TOKEN_STRING,        /* String literal */
    TOKEN_IDENTIFIER,    /* Variable name or label */

    /* Operators */
    TOKEN_PLUS,          /* + */
    TOKEN_MINUS,         /* - */
    TOKEN_MULTIPLY,      /* * */
    TOKEN_DIVIDE,        /* / */
    TOKEN_POWER,         /* ^ */
    TOKEN_EQUALS,        /* = */
    TOKEN_LT,            /* < */
    TOKEN_GT,            /* > */
    TOKEN_LE,            /* <= */
    TOKEN_GE,            /* >= */
    TOKEN_NE,            /* <> */
    TOKEN_LPAREN,        /* ( */
    TOKEN_RPAREN,        /* ) */
    TOKEN_COMMA,         /* , */
    TOKEN_SEMICOLON,     /* ; */
    TOKEN_COLON,         /* : */
    TOKEN_HASH,          /* # */

    /* Keywords */
    TOKEN_PRINT,
    TOKEN_LET,
    TOKEN_GOTO,
    TOKEN_GOSUB,
    TOKEN_RETURN,
    TOKEN_IF,
    TOKEN_THEN,
    TOKEN_FOR,
    TOKEN_TO,
    TOKEN_STEP,
    TOKEN_NEXT,
    TOKEN_DIM,
    TOKEN_INPUT,
    TOKEN_END,
    TOKEN_REM,
    TOKEN_DATA,
    TOKEN_READ,
    TOKEN_RESTORE,
    TOKEN_ON,
    TOKEN_AND,
    TOKEN_OR,
    TOKEN_NOT,
    TOKEN_MOD,

    /* Graphics/Sound commands */
    TOKEN_GRAPHICS,
    TOKEN_COLOR,
    TOKEN_PLOT,
    TOKEN_DRAWTO,
    TOKEN_SETCOLOR,
    TOKEN_POSITION,
    TOKEN_LOCATE,
    TOKEN_SOUND,
    TOKEN_POKE,
    TOKEN_PEEK,
    TOKEN_SLEEP,

    /* Built-in functions */
    TOKEN_ATN,
    TOKEN_COS,
    TOKEN_SIN,
    TOKEN_SQR,
    TOKEN_INT,
    TOKEN_ABS,
    TOKEN_SGN,
    TOKEN_EXP,
    TOKEN_LOG,
    TOKEN_RND,
    TOKEN_LEN,
    TOKEN_CHR,
    TOKEN_ASC,
    TOKEN_VAL,
    TOKEN_STR,
    TOKEN_LEFT,
    TOKEN_RIGHT,
    TOKEN_MID,

    TOKEN_LIST,
    TOKEN_RUN,
    TOKEN_NEW,
    TOKEN_CLR
} TokenType;

/* Token structure */
typedef struct {
    TokenType type;
    union {
        double number;
        char *string;
    } value;
    int line;       /* Source line number where token appears */
    int column;     /* Source column number */
} Token;

/* Lexer state */
typedef struct {
    const char *input;
    size_t pos;
    size_t length;
    int line;
    int column;
    int error;
    char error_msg[256];
} Lexer;

/* Function declarations */
void lexer_init(Lexer *lexer, const char *input);
void lexer_free(Lexer *lexer);
Token lexer_next_token(Lexer *lexer);
void token_free(Token *token);
const char *token_type_name(TokenType type);

/* Helper to tokenize entire input into array (for testing) */
Token *lexer_tokenize_all(const char *input, size_t *count);
void tokens_free(Token *tokens, size_t count);

#endif /* LEXER_H */
