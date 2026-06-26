#ifndef TOKENS_H
#define TOKENS_H

#include <string>

enum TokenType {
    TOK_INT_KW,
    TOK_PRINT_KW,
    TOK_IDENTIFIER,
    TOK_NUMBER,
    TOK_ASSIGN,      // =
    TOK_SEMICOLON,   // ;
    TOK_PLUS,        // +
    TOK_MINUS,       // -
    TOK_MUL,         // *
    TOK_DIV,         // /
    TOK_LPAREN,      // (
    TOK_RPAREN,      // )
    TOK_LBRACE,      // {
    TOK_RBRACE,      // }
    TOK_IF,
    TOK_ELSE,
    TOK_WHILE,
    // comparisons
    TOK_EQ,  // ==
    TOK_NE,  // !=
    TOK_LT,  // <
    TOK_LE,  // <=
    TOK_GT,  // >
    TOK_GE,  // >=
    TOK_END,
    TOK_UNKNOWN
};

struct Token {
    TokenType type;
    std::string text;
    int line;
};

#endif
