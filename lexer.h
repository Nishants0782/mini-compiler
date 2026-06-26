#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>
#include "tokens.h"

class Lexer {
public:
    explicit Lexer(const std::string &src);
    std::vector<Token> tokenize();

private:
    std::string src;
    size_t pos;
    int line;

    char peek() const;
    char get();
    void skipWhitespace();
    bool startsWith(const std::string &s) const;
};

#endif
