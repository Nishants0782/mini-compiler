#include "parser.h"
#include <stdexcept>
#include <cstdlib>
#include <string>
#include <memory>

Parser::Parser(const std::vector<Token> &toks) : tokens(toks), pos(0) {}

const Token &Parser::peek() const { return tokens[pos]; }
const Token &Parser::get() { return tokens[pos++]; }

bool Parser::accept(TokenType t) {
    if (peek().type == t) { get(); return true; }
    return false;
}
void Parser::expect(TokenType t, const std::string &msg) {
    if (peek().type != t) {
        throw std::runtime_error("Parse error: " + msg + " at line " + std::to_string(peek().line));
    }
    get();
}

std::unique_ptr<Block> Parser::parseProgram() {
    auto blk = std::make_unique<Block>();
    while (peek().type != TOK_END) {
        blk->statements.push_back(parseStatement());
    }
    return blk;
}

StmtPtr Parser::parseStatement() {
    if (peek().type == TOK_INT_KW) {
        // declaration
        get(); // consume int
        if (peek().type != TOK_IDENTIFIER)
            throw std::runtime_error("Expected identifier after int");
        std::string name = get().text;

        ExprPtr init = nullptr; // optional initializer
        if (accept(TOK_ASSIGN)) {
            init = parseExpression();
        }

        expect(TOK_SEMICOLON, "expected ';' after declaration");
        return std::make_unique<Decl>(Decl{name, std::move(init)});
    }
    else if (peek().type == TOK_IDENTIFIER) {
        // assignment
        std::string name = get().text;
        expect(TOK_ASSIGN, "expected '=' in assignment");
        ExprPtr val = parseExpression();
        expect(TOK_SEMICOLON, "expected ';' after assignment");
        return std::make_unique<Assign>(Assign{name, std::move(val)});
    }
    else if (peek().type == TOK_PRINT_KW) {
        get();
        expect(TOK_LPAREN, "expected '(' after print");
        ExprPtr e = parseExpression();
        expect(TOK_RPAREN, "expected ')' after print expression");
        expect(TOK_SEMICOLON, "expected ';' after print");
        return std::make_unique<Print>(Print{std::move(e)});
    }
    else if (peek().type == TOK_IF) {
        get();
        expect(TOK_LPAREN, "expected '(' after if");
        ExprPtr cond = parseExpression();
        expect(TOK_RPAREN, "expected ')' after if condition");
        auto thenBlock = parseBlock();
        std::unique_ptr<Block> elseBlock = nullptr;
        if (accept(TOK_ELSE)) {
            elseBlock = parseBlock();
        }
        return std::make_unique<IfStmt>(IfStmt{std::move(cond), std::move(thenBlock), std::move(elseBlock)});
    }
    else if (peek().type == TOK_WHILE) {
        get();
        expect(TOK_LPAREN, "expected '(' after while");
        ExprPtr cond = parseExpression();
        expect(TOK_RPAREN, "expected ')' after while condition");
        auto body = parseBlock();
        return std::make_unique<WhileStmt>(WhileStmt{std::move(cond), std::move(body)});
    }
    else if (peek().type == TOK_LBRACE) {
        return parseBlock();
    }
    else {
        throw std::runtime_error("Unknown statement at line " + std::to_string(peek().line));
    }
}

std::unique_ptr<Block> Parser::parseBlock() {
    expect(TOK_LBRACE, "expected '{' to start block");
    auto block = std::make_unique<Block>();
    while (peek().type != TOK_RBRACE) {
        block->statements.push_back(parseStatement());
    }
    expect(TOK_RBRACE, "expected '}' to end block");
    return block;
}

// Expression parsing with precedence
ExprPtr Parser::parseExpression() {
    return parseEquality();
}

ExprPtr Parser::parseEquality() {
    ExprPtr left = parseRelational();
    while (peek().type == TOK_EQ || peek().type == TOK_NE) {
        std::string op = (peek().type == TOK_EQ ? "==" : "!=");
        get();
        ExprPtr right = parseRelational();
        left = std::make_unique<BinaryExpr>(BinaryExpr{ op, std::move(left), std::move(right) });
    }
    return left;
}

ExprPtr Parser::parseRelational() {
    ExprPtr left = parseTerm();
    while (peek().type == TOK_LT || peek().type == TOK_LE || peek().type == TOK_GT || peek().type == TOK_GE) {
        std::string op;
        switch (peek().type) {
            case TOK_LT: op = "<"; break;
            case TOK_LE: op = "<="; break;
            case TOK_GT: op = ">"; break;
            case TOK_GE: op = ">="; break;
            default: break;
        }
        get();
        ExprPtr right = parseTerm();
        left = std::make_unique<BinaryExpr>(BinaryExpr{ op, std::move(left), std::move(right) });
    }
    return left;
}

ExprPtr Parser::parseTerm() {
    ExprPtr left = parseFactor();
    while (peek().type == TOK_PLUS || peek().type == TOK_MINUS) {
        std::string op = (peek().type == TOK_PLUS ? "+" : "-");
        get();
        ExprPtr right = parseFactor();
        left = std::make_unique<BinaryExpr>(BinaryExpr{ op, std::move(left), std::move(right) });
    }
    return left;
}

ExprPtr Parser::parseFactor() {
    ExprPtr left = parsePrimary();
    while (peek().type == TOK_MUL || peek().type == TOK_DIV) {
        std::string op = (peek().type == TOK_MUL ? "*" : "/");
        get();
        ExprPtr right = parsePrimary();
        left = std::make_unique<BinaryExpr>(BinaryExpr{ op, std::move(left), std::move(right) });
    }
    return left;
}

ExprPtr Parser::parsePrimary() {
    if (peek().type == TOK_NUMBER) {
        int val = std::stoi(get().text);
        return std::make_unique<NumberExpr>(NumberExpr{val});
    }
    else if (peek().type == TOK_IDENTIFIER) {
        std::string name = get().text;
        return std::make_unique<VarExpr>(VarExpr{name});
    }
    else if (accept(TOK_LPAREN)) {
        ExprPtr e = parseExpression();
        expect(TOK_RPAREN, "expected ')' after expression");
        return e;
    }
    else {
        throw std::runtime_error("Unexpected token in expression at line " + std::to_string(peek().line));
    }
}
