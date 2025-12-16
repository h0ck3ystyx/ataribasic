#include <stdio.h>
#include "lexer.h"

int main() {
    size_t count;
    Token *tokens = lexer_tokenize_all("REM THIS IS A COMMENT", &count);

    printf("Token count: %zu\n", count);
    for (size_t i = 0; i < count; i++) {
        printf("Token %zu: type=%d", i, tokens[i].type);
        if (tokens[i].type == TOKEN_STRING || tokens[i].type == TOKEN_IDENTIFIER) {
            printf(", string='%s'", tokens[i].value.string);
        } else if (tokens[i].type == TOKEN_NUMBER) {
            printf(", number=%f", tokens[i].value.number);
        }
        printf("\n");
    }

    tokens_free(tokens, count);
    return 0;
}
