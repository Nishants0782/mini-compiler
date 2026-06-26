#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include "tokens.h"
#include "ast.h"

class Parser {
public:
    explicit Parser(const std::vector<Token> &toks);
    std::unique_ptr<Block> parseProgram(); // top-level block

private:
    const std::vector<Token> tokens;
    size_t pos;

    const Token &peek() const;
    const Token &get();
    bool accept(TokenType t);
    void expect(TokenType t, const std::string &msg);

    // parsing helpers
    StmtPtr parseStatement();
    std::unique_ptr<Block> parseBlock();
    ExprPtr parseExpression();
    ExprPtr parseEquality();
    ExprPtr parseRelational();
    ExprPtr parseTerm();
    ExprPtr parseFactor();
    ExprPtr parsePrimary();
};

#endif
