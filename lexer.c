#include "lexer.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

/* Keyword lookup table */
typedef struct {
    const char *keyword;
    TokenType type;
} Keyword;

static Keyword keywords[] = {
    {"PRINT", TOKEN_PRINT},
    {"LET", TOKEN_LET},
    {"GOTO", TOKEN_GOTO},
    {"GOSUB", TOKEN_GOSUB},
    {"RETURN", TOKEN_RETURN},
    {"IF", TOKEN_IF},
    {"THEN", TOKEN_THEN},
    {"FOR", TOKEN_FOR},
    {"TO", TOKEN_TO},
    {"STEP", TOKEN_STEP},
    {"NEXT", TOKEN_NEXT},
    {"DIM", TOKEN_DIM},
    {"INPUT", TOKEN_INPUT},
    {"END", TOKEN_END},
    {"REM", TOKEN_REM},
    {"DATA", TOKEN_DATA},
    {"READ", TOKEN_READ},
    {"RESTORE", TOKEN_RESTORE},
    {"ON", TOKEN_ON},
    {"AND", TOKEN_AND},
    {"OR", TOKEN_OR},
    {"NOT", TOKEN_NOT},
    {"MOD", TOKEN_MOD},
    {"GRAPHICS", TOKEN_GRAPHICS},
    {"COLOR", TOKEN_COLOR},
    {"PLOT", TOKEN_PLOT},
    {"DRAWTO", TOKEN_DRAWTO},
    {"SETCOLOR", TOKEN_SETCOLOR},
    {"POSITION", TOKEN_POSITION},
    {"LOCATE", TOKEN_LOCATE},
    {"SOUND", TOKEN_SOUND},
    {"POKE", TOKEN_POKE},
    {"PEEK", TOKEN_PEEK},
    {"SLEEP", TOKEN_SLEEP},
    {"ATN", TOKEN_ATN},
    {"COS", TOKEN_COS},
    {"SIN", TOKEN_SIN},
    {"SQR", TOKEN_SQR},
    {"INT", TOKEN_INT},
    {"ABS", TOKEN_ABS},
    {"SGN", TOKEN_SGN},
    {"EXP", TOKEN_EXP},
    {"LOG", TOKEN_LOG},
    {"RND", TOKEN_RND},
    {"LEN", TOKEN_LEN},
    {"CHR", TOKEN_CHR},
    {"ASC", TOKEN_ASC},
    {"VAL", TOKEN_VAL},
    {"STR", TOKEN_STR},
    {"LEFT", TOKEN_LEFT},
    {"RIGHT", TOKEN_RIGHT},
    {"MID", TOKEN_MID},
    {"LIST", TOKEN_LIST},
    {"RUN", TOKEN_RUN},
    {"NEW", TOKEN_NEW},
    {"CLR", TOKEN_CLR},
    {NULL, TOKEN_EOF}
};

void lexer_init(Lexer *lexer, const char *input) {
    lexer->input = input;
    lexer->pos = 0;
    lexer->length = strlen(input);
    lexer->line = 1;
    lexer->column = 1;
    lexer->error = 0;
    lexer->error_msg[0] = '\0';
}

void lexer_free(Lexer *lexer) {
    /* Nothing to free for now */
    (void)lexer;
}

void token_free(Token *token) {
    if (token->type == TOKEN_STRING || token->type == TOKEN_IDENTIFIER) {
        if (token->value.string != NULL) {
            free(token->value.string);
            token->value.string = NULL;
        }
    }
}

static char peek(Lexer *lexer) {
    if (lexer->pos >= lexer->length) {
        return '\0';
    }
    return lexer->input[lexer->pos];
}

static char advance(Lexer *lexer) {
    if (lexer->pos >= lexer->length) {
        return '\0';
    }
    char ch = lexer->input[lexer->pos++];
    if (ch == '\n') {
        lexer->line++;
        lexer->column = 1;
    } else {
        lexer->column++;
    }
    return ch;
}

static void skip_whitespace(Lexer *lexer) {
    while (peek(lexer) == ' ' || peek(lexer) == '\t' || peek(lexer) == '\r') {
        advance(lexer);
    }
}

static Token make_token(TokenType type, int line, int column) {
    Token token;
    token.type = type;
    token.line = line;
    token.column = column;
    token.value.number = 0;
    return token;
}

static Token make_number_token(double value, int line, int column) {
    Token token = make_token(TOKEN_NUMBER, line, column);
    token.value.number = value;
    return token;
}

static Token make_string_token(const char *str, int line, int column) {
    Token token = make_token(TOKEN_STRING, line, column);
    token.value.string = strdup(str);
    return token;
}

static Token make_identifier_token(const char *str, int line, int column) {
    Token token = make_token(TOKEN_IDENTIFIER, line, column);
    token.value.string = strdup(str);
    return token;
}

static Token lex_number(Lexer *lexer) {
    int line = lexer->line;
    int column = lexer->column;
    char buffer[256];
    int i = 0;

    while (isdigit(peek(lexer)) || peek(lexer) == '.') {
        buffer[i++] = advance(lexer);
        if (i >= 255) break;
    }
    buffer[i] = '\0';

    double value = atof(buffer);
    return make_number_token(value, line, column);
}

static Token lex_string(Lexer *lexer) {
    int line = lexer->line;
    int column = lexer->column;
    char buffer[256];
    int i = 0;

    advance(lexer);  /* Skip opening quote */

    while (peek(lexer) != '"' && peek(lexer) != '\0' && peek(lexer) != '\n') {
        buffer[i++] = advance(lexer);
        if (i >= 255) break;
    }

    if (peek(lexer) == '"') {
        advance(lexer);  /* Skip closing quote */
    }

    buffer[i] = '\0';
    return make_string_token(buffer, line, column);
}

static TokenType lookup_keyword(const char *str) {
    for (int i = 0; keywords[i].keyword != NULL; i++) {
        if (strcasecmp(str, keywords[i].keyword) == 0) {
            return keywords[i].type;
        }
    }
    return TOKEN_IDENTIFIER;
}

static Token lex_identifier_or_keyword(Lexer *lexer) {
    int line = lexer->line;
    int column = lexer->column;
    char buffer[256];
    int i = 0;

    /* Read alphanumeric characters */
    while (isalnum(peek(lexer)) || peek(lexer) == '_') {
        buffer[i++] = advance(lexer);
        if (i >= 255) break;
    }

    /* Check for string variable suffix $ */
    if (peek(lexer) == '$') {
        buffer[i++] = advance(lexer);
    }

    buffer[i] = '\0';

    /* Check if it's a keyword */
    TokenType type = lookup_keyword(buffer);
    if (type != TOKEN_IDENTIFIER) {
        return make_token(type, line, column);
    }

    return make_identifier_token(buffer, line, column);
}

Token lexer_next_token(Lexer *lexer) {
    skip_whitespace(lexer);

    int line = lexer->line;
    int column = lexer->column;
    char ch = peek(lexer);

    if (ch == '\0') {
        return make_token(TOKEN_EOF, line, column);
    }

    if (ch == '\n') {
        advance(lexer);
        return make_token(TOKEN_EOL, line, column);
    }

    if (isdigit(ch)) {
        return lex_number(lexer);
    }

    if (ch == '"') {
        return lex_string(lexer);
    }

    if (isalpha(ch)) {
        return lex_identifier_or_keyword(lexer);
    }

    /* Single character tokens and operators */
    advance(lexer);

    switch (ch) {
        case '+': return make_token(TOKEN_PLUS, line, column);
        case '-': return make_token(TOKEN_MINUS, line, column);
        case '*': return make_token(TOKEN_MULTIPLY, line, column);
        case '/': return make_token(TOKEN_DIVIDE, line, column);
        case '^': return make_token(TOKEN_POWER, line, column);
        case '(': return make_token(TOKEN_LPAREN, line, column);
        case ')': return make_token(TOKEN_RPAREN, line, column);
        case ',': return make_token(TOKEN_COMMA, line, column);
        case ';': return make_token(TOKEN_SEMICOLON, line, column);
        case ':': return make_token(TOKEN_COLON, line, column);
        case '#': return make_token(TOKEN_HASH, line, column);
        case '=': return make_token(TOKEN_EQUALS, line, column);

        case '<':
            if (peek(lexer) == '=') {
                advance(lexer);
                return make_token(TOKEN_LE, line, column);
            } else if (peek(lexer) == '>') {
                advance(lexer);
                return make_token(TOKEN_NE, line, column);
            }
            return make_token(TOKEN_LT, line, column);

        case '>':
            if (peek(lexer) == '=') {
                advance(lexer);
                return make_token(TOKEN_GE, line, column);
            }
            return make_token(TOKEN_GT, line, column);

        default:
            /* Unknown character - return EOF for now */
            return make_token(TOKEN_EOF, line, column);
    }
}

const char *token_type_name(TokenType type) {
    switch (type) {
        case TOKEN_EOF: return "EOF";
        case TOKEN_EOL: return "EOL";
        case TOKEN_NUMBER: return "NUMBER";
        case TOKEN_STRING: return "STRING";
        case TOKEN_IDENTIFIER: return "IDENTIFIER";
        case TOKEN_PLUS: return "PLUS";
        case TOKEN_MINUS: return "MINUS";
        case TOKEN_MULTIPLY: return "MULTIPLY";
        case TOKEN_DIVIDE: return "DIVIDE";
        case TOKEN_POWER: return "POWER";
        case TOKEN_EQUALS: return "EQUALS";
        case TOKEN_LT: return "LT";
        case TOKEN_GT: return "GT";
        case TOKEN_LE: return "LE";
        case TOKEN_GE: return "GE";
        case TOKEN_NE: return "NE";
        case TOKEN_LPAREN: return "LPAREN";
        case TOKEN_RPAREN: return "RPAREN";
        case TOKEN_COMMA: return "COMMA";
        case TOKEN_SEMICOLON: return "SEMICOLON";
        case TOKEN_COLON: return "COLON";
        case TOKEN_HASH: return "HASH";
        case TOKEN_PRINT: return "PRINT";
        case TOKEN_LET: return "LET";
        case TOKEN_GOTO: return "GOTO";
        case TOKEN_GOSUB: return "GOSUB";
        case TOKEN_RETURN: return "RETURN";
        case TOKEN_IF: return "IF";
        case TOKEN_THEN: return "THEN";
        case TOKEN_FOR: return "FOR";
        case TOKEN_TO: return "TO";
        case TOKEN_STEP: return "STEP";
        case TOKEN_NEXT: return "NEXT";
        case TOKEN_DIM: return "DIM";
        case TOKEN_INPUT: return "INPUT";
        case TOKEN_END: return "END";
        case TOKEN_REM: return "REM";
        case TOKEN_GRAPHICS: return "GRAPHICS";
        case TOKEN_COLOR: return "COLOR";
        case TOKEN_PLOT: return "PLOT";
        case TOKEN_DRAWTO: return "DRAWTO";
        case TOKEN_SETCOLOR: return "SETCOLOR";
        case TOKEN_POSITION: return "POSITION";
        case TOKEN_LOCATE: return "LOCATE";
        case TOKEN_SOUND: return "SOUND";
        case TOKEN_POKE: return "POKE";
        case TOKEN_PEEK: return "PEEK";
        case TOKEN_SLEEP: return "SLEEP";
        case TOKEN_SIN: return "SIN";
        case TOKEN_COS: return "COS";
        case TOKEN_ATN: return "ATN";
        case TOKEN_SQR: return "SQR";
        case TOKEN_INT: return "INT";
        case TOKEN_ABS: return "ABS";
        default: return "UNKNOWN";
    }
}

Token *lexer_tokenize_all(const char *input, size_t *count) {
    Lexer lexer;
    lexer_init(&lexer, input);

    /* First pass: count tokens */
    size_t capacity = 16;
    Token *tokens = malloc(sizeof(Token) * capacity);
    *count = 0;

    while (1) {
        Token token = lexer_next_token(&lexer);

        /* Expand array if needed */
        if (*count >= capacity) {
            capacity *= 2;
            tokens = realloc(tokens, sizeof(Token) * capacity);
        }

        tokens[*count] = token;
        (*count)++;

        /* Special handling for REM - read rest of line as comment string */
        if (token.type == TOKEN_REM) {
            /* Don't skip whitespace - include it in the comment */
            char buffer[256];
            int i = 0;
            while (peek(&lexer) != '\n' && peek(&lexer) != '\0') {
                buffer[i++] = advance(&lexer);
                if (i >= 255) break;
            }
            buffer[i] = '\0';

            Token comment = make_string_token(buffer, token.line, token.column);

            if (*count >= capacity) {
                capacity *= 2;
                tokens = realloc(tokens, sizeof(Token) * capacity);
            }

            tokens[*count] = comment;
            (*count)++;
        }

        if (token.type == TOKEN_EOF) {
            break;
        }
    }

    lexer_free(&lexer);
    return tokens;
}

void tokens_free(Token *tokens, size_t count) {
    for (size_t i = 0; i < count; i++) {
        token_free(&tokens[i]);
    }
    free(tokens);
}
