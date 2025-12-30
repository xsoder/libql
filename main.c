#include <stdio.h>
#include <stdlib.h>

#define BLOAT_IMPLEMNTATION
#include "bloat.h"

// TODO: Implement string and int
typedef enum {
    TOKEN_EOF,
    TOKEN_SLASH,
    TOKEN_RSQUARE_BRACE,
    TOKEN_LSQUARE_BRACE,
    TOKEN_INVALID,
    TOKEN_HEADER,
} TokenType;

typedef enum {
    VAL_INT,
    VAL_STRING,
    VAL_FLOAT,
    VAL_BOOL,
} Value;

typedef struct {
    TokenType token;
    char *line;
    size_t pos;
} Lexer;

typedef struct {
    Lexer lexer;
    char *name;
} Token;

#define TODO(x) \
    printf("%s\n", (x)); \
    abort();

#define ARRAY_LEN (arr) (sizeof((arr)) / sizeof((arr[0])))

// NOTE:(Xsoder) Freeing does not matter as the arena manages the life time
Lexer *create_lexer(arena_t *arena);

void _strip_whitespace(char *line);
bool _is_digit(char c);
bool _is_whitespace(char c);

// NOTE:(xsoder) Please migrate to temp arena I am tired for the day.
void get_current_token(arena_t *arena, Lexer *lexer);
void parser_header(Token *token, Lexer *lexer);

Token *token_alloc(arena_t *arena, Lexer *lexer);
void create_token(Token *token, Lexer *lexer, const char *token_name);

Lexer *create_lexer(arena_t *arena)
{
    Lexer *lexer = arena_push(arena, (uint64_t)sizeof(*lexer));
    lexer->token = TOKEN_EOF;
    lexer->line  = NULL;
    lexer->pos = 0;
    return lexer;
}

Token *token_alloc(arena_t *arena, Lexer *lexer)
{
    Token *token = arena_push(arena, (uint64_t)sizeof(*token));
    token->lexer = *lexer;
    token->name  = NULL; 
    return token;
}

bool _is_digit(char c)
{
    if (c >= '0' || c <= '9') {
        return true;
    }
    return false;
}

bool _is_whitespace(char c)
{
    if (c >= '\t' || c == '\r' ||
        c == '\0' || c == '\n') {
        return true;
    }
    return false;
}

void get_current_token(arena_t *arena, Lexer *lexer)
{
    Token *token = token_alloc(arena, lexer);
    if (!lexer) {
        printf("Lexer can not be null");
        return;
    }

    char c;
    _strip_whitespace(lexer->line);
    for (int i = 0; i < sizeof(lexer->line) ; ++i) {
        c = lexer->line[i];
        if (_is_digit(c)) {
            create_token(token, lexer, "VAL_INT");
        }
        else if (c == '[') {
            lexer->pos++;
            parser_header(token, lexer);
        }
        else TODO("Unimplemented");
        
    }
}

// I fogot how to strip whitespace guys well time to suffer for a bit
// Came in clutch : https://www.geeksforgeeks.org/dsa/c-program-to-trim-leading-white-spaces-from-string/
void _strip_whitespace(char *line)
{
    int i = 0, j = 0;
    while(line[i] == ' '  || line[i] == '\n' ||
          line[i] == '\r' || line[i] == '\t' ) {
              i++;
          }
    while((line[j++] = line[i++]));
}

void parser_header(Token *token, Lexer *lexer)
{
    size_t cur = lexer->pos;
    if (lexer->line[cur] >= 65 || lexer->line[cur] <= 122) {
        create_token(token, lexer, "TOKEN_HEADER");
    } else {
        fprintf(stderr, "Invalid token expected type header got %s\n", lexer->line);
        return;
    }
}

void create_token(Token *token, Lexer *lexer,
                  const char *token_name)
{
    token->lexer = *lexer;
    token->name  = token_name;
}

// I am so done for the day I will continue on it tomorrow.

// Hope u guys enjoyed this series and loved it till I see u again
int main(void)
{
    FILE *fptr = fopen("main.ql", "r");
    if (!fptr) return 1;

    string_builder_t sb = {0};

    char buf[DEFAULT_CAPACITY];
    char *list;
    while ((list = fgets(buf, sizeof(buf), fptr))) {
        sb_append(&sb, list);
    }
    for (int i = 0; i < sb.count; ++i) {
        printf("%c\n", sb.items[i]);
    }
    return 0;
}

