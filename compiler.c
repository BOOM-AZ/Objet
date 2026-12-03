/*

clang compiler.c -o objetCompiler
./objetCompiler compiler.objet
./objet.out

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum {
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_SEMICOLON,

    TOK_LBRACE,
    TOK_RBRACE,
    
    // numerical operators
    TOK_PLUS,
    TOK_MINUS,
    TOK_MUL,
    TOK_DIV,

    // boolean operators
    TOK_DOUBLEEQUALS,
    TOK_GREATERTHAN,
    TOK_LESSERTHAN,
    TOK_LESSEREQUALS,
    TOK_GREATEREQUALS,
    TOK_OR,
    TOK_AND,
    TOK_NOT,

    TOK_WHILE,
    TOK_IF,
    TOK_ELSE,

    // value types
    TOK_STRING,
    TOK_NUMBER,
    TOK_BOOL,
    TOK_TRUE,
    TOK_FALSE,

    TOK_DOUBLE,
    TOK_PRINT,
    TOK_INT,
    TOK_EQUALS,
    
    TOK_RETURN,
    TOK_VOID,
    TOK_COMMA,

    TOK_NAME,
    
    TOK_EOF
} TOKENTYPE;

typedef struct {
    TOKENTYPE type;
    char text[256];
} TOKEN;

// int test(int a, int b) { return a + b; }
// int test = 0;

TOKEN TOKENS[1000];
int token_count = 0;
int pos = 0;

TOKEN peek() {
    return TOKENS[pos];
}

void expect(TOKENTYPE expected) {
    if (peek().type == expected) {
        pos++;
    } else {
        printf("Syntax Error! Unexpected token: %s\n", peek().text);
        exit(1);
    }
}

void tokenize(const char *src) {
    int i = 0;
    while (src[i] != '\0') {

        // if a space, skip
        if (isspace(src[i])) 
        {
            i++;
            continue;
        } 

        // check comment
        if (src[i] == '/' && src[i + 1] == '/') {
            while (src[i] != '\n' && src[i] != '\0') {
                i++;
            }
            continue;
        } 
        // check multi-line comment
        else if (src[i] == '/' && src[i + 1] == '*') {
            i += 2;
            while (!(src[i] == '*' && src[i + 1] == '/') && src[i] != '\0') {
                i++;
            }
            if (src[i] == '*') i += 2;
            continue;
        }

        

        if (src[i] == '=' && src[i + 1] == '=') {
            TOKENS[token_count++] = (TOKEN){TOK_DOUBLEEQUALS, "=="};
            i += 2;
        }
        else if (src[i] == '=') {
            TOKENS[token_count++] = (TOKEN){TOK_EQUALS, "="};
            i++;
        }
        else if (src[i] == '>' && src[i + 1] == '=') {
            TOKENS[token_count++] = (TOKEN){TOK_GREATEREQUALS, ">="};
            i += 2;
        }
        else if (src[i] == '>') {
            TOKENS[token_count++] = (TOKEN){TOK_GREATERTHAN, ">"};
            i++;
        }
        else if (src[i] == '<' && src[i + 1] == '=') {
            TOKENS[token_count++] = (TOKEN){TOK_LESSEREQUALS, "<="};
            i += 2;
        }
        else if (src[i] == '<') {
            TOKENS[token_count++] = (TOKEN){TOK_LESSERTHAN, "<"};
            i++;
        }
        else if (src[i] == '|' && src[i + 1] == '|') {
            TOKENS[token_count++] = (TOKEN){TOK_OR, "||"};
            i += 2;
        }
        else if (src[i] == '&' && src[i + 1] == '&') {
            TOKENS[token_count++] = (TOKEN){TOK_AND, "&&"};
            i += 2;
        }
        else if (src[i] == '!') {
            TOKENS[token_count++] = (TOKEN){TOK_NOT, "!"};
            i++;
        }

        // check for LPAREN
        else if (src[i] == '(') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_LPAREN, "("};
            i++;
        } 
        // check for RPAREN
        else if (src[i] == ')') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_RPAREN, ")"};
            i++;
        } 
        // check for SEMICOLON
        else if (src[i] == ';') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_SEMICOLON, ";"};
            i++;
        } 
        // check for LBRACE
        else if (src[i] == '{') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_LBRACE, "{"};
            i++;
        } 
        // check for RBRACE
        else if (src[i] == '}') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_RBRACE, "}"};
            i++;
        }
        // check for COMMA
        else if (src[i] == ',') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_COMMA, ","};
            i++;
        }

        // all for these tcheck for numerical operators
        // check PLUS
        else if (src[i] == '+') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_PLUS, "+"};
            i++;
        }
        // check MINUS
        else if (src[i] == '-') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_MINUS, "-"};
            i++;
        }
        // check MUL
        else if (src[i] == '*') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_MUL, "*"};
            i++;
        }
        // check DIV
        else if (src[i] == '/') 
        {
            TOKENS[token_count++] = (TOKEN){TOK_DIV, "/"};
            i++;
        }

        // checks for STRING
        else if (src[i] == '"') 
        {
            int start = i++; // include opening quote
            while (src[i] != '"' && src[i] != '\0') i++;
            i++; // include closing

            TOKEN t = {TOK_STRING, ""};
            strncpy(t.text, &src[start], i - start);
            t.text[i - start] = '\0';
            TOKENS[token_count++] = t;
        }
        // check for NUMBER
        else if (isdigit(src[i])) {
            int start = i;
            int has_dot = 0;
            while (isdigit(src[i]) || (src[i] == '.' && !has_dot)) {
                if (src[i] == '.') has_dot = 1;
                i++;
            }

            TOKEN t = {TOK_NUMBER, ""};
            strncpy(t.text, &src[start], i - start);
            t.text[i - start] = '\0';
            TOKENS[token_count++] = t;
        }

        // check for stuff and functions
        else if (isalpha(src[i]) || src[i] == '_') {
            int start = i;
            while (isalnum(src[i]) || src[i] == '_') i++;

            TOKEN t = {TOK_NAME, ""};
            strncpy(t.text, &src[start], i - start);
            t.text[i - start] = '\0';

            // rest of functions
            if (strcmp(t.text, "print") == 0) {
                t.type = TOK_PRINT;
            } else if (strcmp(t.text, "int") == 0) {
                t.type = TOK_INT;
            } else if (strcmp(t.text, "double") == 0) {
                t.type = TOK_DOUBLE;
            } else if (strcmp(t.text, "void") == 0) {
                t.type = TOK_VOID;
            } else if (strcmp(t.text, "bool") == 0) {
                t.type = TOK_BOOL;
            } else if (strcmp(t.text, "true") == 0) {
                t.type = TOK_TRUE;
            } else if (strcmp(t.text, "false") == 0) {
                t.type = TOK_FALSE;
            } else if (strcmp(t.text, "if") == 0) {
                t.type = TOK_IF;
            } else if (strcmp(t.text, "while") == 0) {
                t.type = TOK_WHILE;
            } else if (strcmp(t.text, "else") == 0) {
                t.type = TOK_ELSE;
            } else if (strcmp(t.text, "return") == 0) {
                t.type = TOK_RETURN;
            }
                        
            TOKENS[token_count++] = t;

        }
        else {
            printf("Lexer Error! Unknown character: '%c'\n", src[i]);
            exit(1);
        }   
    }
    TOKENS[token_count++] = (TOKEN){TOK_EOF, ""};
}

char* read_entire_file(FILE *file) {
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    // +1 byte for '\0'
    char *buffer = malloc(length + 1);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }

    fread(buffer, 1, length, file);
    buffer[length] = '\0';

    return buffer;
}

void parse_expression(FILE *out_c);

void parse_term(FILE *out_c) {
    TOKEN tok = peek();
    // all parsable tokens
    if (tok.type == TOK_LPAREN) {
        expect(TOK_LPAREN);
            fprintf(out_c, "(");
            parse_expression(out_c);
        expect(TOK_RPAREN);
        fprintf(out_c, ")");
    }
    else if (tok.type == TOK_NAME) {
        pos++;
        fprintf(out_c, "%s", tok.text);

        // check if func call
        if (peek().type == TOK_LPAREN) {
            expect(TOK_LPAREN);
            fprintf(out_c, "(");
            while (peek().type != TOK_RPAREN && peek().type != TOK_EOF) {
                parse_expression(out_c);
                if (peek().type == TOK_COMMA) {
                    expect(TOK_COMMA);
                    fprintf(out_c, ", ");
                }
            }
            expect(TOK_RPAREN);
            fprintf(out_c, ")");
        }
    } 
    else if (tok.type == TOK_NUMBER || tok.type == TOK_NAME || tok.type == TOK_TRUE || tok.type || TOK_FALSE) {
        pos++;
        fprintf(out_c, "%s", tok.text);
    } else {
        printf("Syntax Error! Expected number or variable, got: %s\n", tok.text);
        exit(1);
    }
}

int is_operator(TOKENTYPE type) {
    return type == TOK_PLUS        || type == TOK_MINUS        ||
           type == TOK_MUL         || type == TOK_DIV          ||
           type == TOK_DOUBLEEQUALS|| type == TOK_GREATERTHAN  ||
           type == TOK_LESSERTHAN  || type == TOK_LESSEREQUALS ||
           type == TOK_GREATEREQUALS || type == TOK_OR ||
           type == TOK_AND || type == TOK_NOT;
}

void parse_expression(FILE *out_c) {
    parse_term(out_c);

    while (is_operator(peek().type)) {
        TOKEN op = peek();
        pos++;
        fprintf(out_c, " %s ", op.text);
        parse_term(out_c);
    }
}

int is_type(TOKENTYPE type) {
    return type == TOK_INT || type == TOK_DOUBLE || 
           type == TOK_BOOL || type == TOK_VOID;
}

void parse_return(FILE *out_c) {
    expect(TOK_RETURN);
    fprintf(out_c, "    return ");
    if (peek().type != TOK_SEMICOLON) {
        parse_expression(out_c);
    }
    fprintf(out_c, ";\n");
    expect(TOK_SEMICOLON);
}

void parse_statement(FILE *out_c);

// actual functions that can be called from .objet files
void parse_print(FILE *out_c) {
    expect(TOK_PRINT);
    expect(TOK_LPAREN);

    fprintf(out_c, "    OBJET_PRINT(");
    if (peek().type == TOK_STRING) {
        fprintf(out_c, "%s", peek().text);
        pos++;
    } else {
        parse_expression(out_c);
    }
    fprintf(out_c, ");\n");

    expect(TOK_RPAREN);
    expect(TOK_SEMICOLON);
}

void parse_function(FILE *out_c) {
    TOKEN return_type = peek();
    if (is_type(return_type.type)) {
        pos++;
    } else {
        printf("Syntax Error. Expected a return type.\n");
        exit(1);
    }
    
    TOKEN func_name = peek();
    expect(TOK_NAME);
    expect(TOK_LPAREN);

    fprintf(out_c, "%s %s(", return_type.text, func_name.text);

    while (peek().type != TOK_RPAREN && peek().type != TOK_EOF) {
        TOKEN param_type = peek();
        pos++; 
        TOKEN param_name = peek();
        expect(TOK_NAME);

        fprintf(out_c, "%s %s", param_type.text, param_name.text);

        if (peek().type == TOK_COMMA) {
            expect(TOK_COMMA);
            fprintf(out_c, " , ");
        }
    }
    expect(TOK_RPAREN);

    if (peek().type == TOK_SEMICOLON) {
        expect(TOK_SEMICOLON);
        fprintf(out_c, ");\n\n");

        return;
    }

    // if regular function definition
    expect(TOK_LBRACE);
    fprintf(out_c, ") {");

    while (peek().type != TOK_RBRACE && peek().type != TOK_EOF) {
        parse_statement(out_c);
    }
    expect(TOK_RBRACE);

    fprintf(out_c, "}\n\n");
}

void parse_int(FILE *out_c) {
    expect(TOK_INT);

    TOKEN name = peek();
    expect(TOK_NAME);

    expect(TOK_EQUALS);

    fprintf(out_c, "    int %s = ", name.text);
    parse_expression(out_c);
    fprintf(out_c, ";\n");

    expect(TOK_SEMICOLON);
}

void parse_double(FILE *out_c) {
    expect(TOK_DOUBLE);

    TOKEN name = peek();
    expect(TOK_NAME);

    expect(TOK_EQUALS);

    fprintf(out_c, "    double %s = ", name.text);
        parse_expression(out_c);
    fprintf(out_c, ";\n");

    expect(TOK_SEMICOLON);
}

void parse_bool(FILE *out_c) {
    expect(TOK_BOOL);

    TOKEN name = peek();
    expect(TOK_NAME);

    expect(TOK_EQUALS);

    fprintf(out_c, "    bool %s = ", name.text);
        parse_expression(out_c);
    fprintf(out_c, ";\n");

    expect(TOK_SEMICOLON);
}

void parse_if(FILE *out_c) {
    expect(TOK_IF);
    expect(TOK_LPAREN);

    fprintf(out_c, "    if (");
        parse_expression(out_c);
    fprintf(out_c, ") {\n");

    expect(TOK_RPAREN);
    expect(TOK_LBRACE);

    while (peek().type != TOK_RBRACE && peek().type != TOK_EOF) {
        parse_statement(out_c);
    }
    expect(TOK_RBRACE);
    fprintf(out_c, "    }\n");

    if (peek().type == TOK_ELSE) {
        expect(TOK_ELSE);
        expect(TOK_LBRACE);
        fprintf(out_c, "    else {\n");

        while (peek().type != TOK_RBRACE && peek().type != TOK_EOF) {
            parse_statement(out_c);
        }
        expect(TOK_RBRACE);
        fprintf(out_c, "    }\n");
    }
}

void parse_while(FILE *out_c) {
    expect(TOK_WHILE);
    expect(TOK_LPAREN);
    
    fprintf(out_c, "    while (");
        parse_expression(out_c);
    fprintf(out_c, ") {");

    expect(TOK_RPAREN);
    expect(TOK_LBRACE);

    while (peek().type != TOK_RBRACE && peek().type != TOK_EOF) {
        parse_statement(out_c);
    }
    expect(TOK_RBRACE);
    fprintf(out_c, "    }\n");
}

void parse_redefinition(FILE *out_c) {

    if (TOKENS[pos + 1].type == TOK_LPAREN) {
        fprintf(out_c, "    ");
        parse_expression(out_c);
        fprintf(out_c, ";\n");
        expect(TOK_SEMICOLON);
        return;
    }

    TOKEN name = peek();
    expect(TOK_NAME);

    expect(TOK_EQUALS);

    fprintf(out_c, "    %s = ", name.text);
        parse_expression(out_c);
    fprintf(out_c, ";\n");

    expect(TOK_SEMICOLON);
}

// parse the program with these two
void parse_statement(FILE *out_c) 
{
    if (peek().type == TOK_PRINT) {
        parse_print(out_c);
    } else if (peek().type == TOK_INT) {
        parse_int(out_c);
    } else if (peek().type == TOK_DOUBLE) {
        parse_double(out_c);
    } else if (peek().type == TOK_BOOL) {
        parse_bool(out_c);
    } else if (peek().type == TOK_IF) {
        parse_if(out_c);
    } else if (peek().type == TOK_WHILE) {
        parse_while(out_c);
    } else if (peek().type == TOK_NAME) {
        parse_redefinition(out_c);
    } else if (peek().type == TOK_RETURN) {
        parse_return(out_c);
    } else {
        printf("Syntax Error! Unknown statement: %s\n", peek().text);
        exit(1);
    }
}

void parse_program(FILE *out_c) {
    while (peek().type != TOK_EOF) {
        if (is_type(peek().type) && TOKENS[pos + 2].type == TOK_LPAREN) {
            parse_function(out_c);
        } else {
            parse_statement(out_c);
        }
    }
}


int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: ./mycompiler <source.txt>\n");
        return 1;
    }

    FILE *src = fopen(argv[1], "r");
    if (!src) {
        perror("Error opening source file");
        return 1;
    }

    char *source_code = read_entire_file(src);
    fclose(src);

    // creates temporary c file from the .objet file
    FILE *out_c = fopen("TEMP.c", "w");
    
    // for any print compat
    fprintf(out_c, "#include <stdio.h>\n");
    fprintf(out_c, "#include <stdbool.h>\n");
    fprintf(out_c, "#define OBJET_PRINT(x) _Generic((x), \\\n");
    fprintf(out_c, "    _Bool: printf(\"%%s\\n\", (x) ? \"true\" : \"false\"), \\\n");
    fprintf(out_c, "    int: printf(\"%%d\\n\", x), \\\n");
    fprintf(out_c, "    double: printf(\"%%g\\n\", x), \\\n");
    fprintf(out_c, "    char*: printf(\"%%s\\n\", x), \\\n");
    fprintf(out_c, "    const char*: printf(\"%%s\\n\", x))\n\n");

    // parse the file
    tokenize(source_code);
    parse_program(out_c);
    //  c
    //  c
    //  c 

    fclose(out_c);

    int status = system("clang TEMP.c -o objet.out");
    remove("TEMP.c");

    if (status == 0) {
        printf("Successfully Compiled.\n");
    } else {
        printf("Compilation Failed.\n");
    }

    return 0;
}

// 133106890171359