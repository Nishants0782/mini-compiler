#include "lexer.h"
#include <cctype>

Lexer::Lexer(const std::string &src_) : src(src_), pos(0), line(1) {}

char Lexer::peek() const {
    return pos < src.size() ? src[pos] : '\0';
}
char Lexer::get() {
    if (pos < src.size()) {
        char c = src[pos++];
        if (c == '\n') ++line;
        return c;
    }
    return '\0';
}
void Lexer::skipWhitespace() {
    while (std::isspace((unsigned char)peek())) get();
}
bool Lexer::startsWith(const std::string &s) const {
    return src.substr(pos, s.size()) == s;
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (peek() != '\0') {
        skipWhitespace();
        char c = peek();
        if (c == '\0') break;

        // multi-char operators first
        if (startsWith("==")) { get(); get(); tokens.push_back({TOK_EQ, "==", line}); continue; }
        if (startsWith("!=")) { get(); get(); tokens.push_back({TOK_NE, "!=", line}); continue; }
        if (startsWith("<=")) { get(); get(); tokens.push_back({TOK_LE, "<=", line}); continue; }
        if (startsWith(">=")) { get(); get(); tokens.push_back({TOK_GE, ">=", line}); continue; }

        if (std::isalpha((unsigned char)c) || c == '_') {
            std::string id;
            while (std::isalnum((unsigned char)peek()) || peek() == '_') id += get();
            Token tk;
            tk.text = id; tk.line = line;
            if (id == "int") tk.type = TOK_INT_KW;
            else if (id == "print") tk.type = TOK_PRINT_KW;
            else if (id == "if") tk.type = TOK_IF;
            else if (id == "else") tk.type = TOK_ELSE;
            else if (id == "while") tk.type = TOK_WHILE;
            else tk.type = TOK_IDENTIFIER;
            tokens.push_back(tk);
            continue;
        }

        if (std::isdigit((unsigned char)c)) {
            std::string num;
            while (std::isdigit((unsigned char)peek())) num += get();
            tokens.push_back({TOK_NUMBER, num, line});
            continue;
        }

        // single char tokens
        switch (get()) {
            case '=': tokens.push_back({TOK_ASSIGN, "=", line}); break;
            case ';': tokens.push_back({TOK_SEMICOLON, ";", line}); break;
            case '+': tokens.push_back({TOK_PLUS, "+", line}); break;
            case '-': tokens.push_back({TOK_MINUS, "-", line}); break;
            case '*': tokens.push_back({TOK_MUL, "*", line}); break;
            case '/': tokens.push_back({TOK_DIV, "/", line}); break;
            case '(': tokens.push_back({TOK_LPAREN, "(", line}); break;
            case ')': tokens.push_back({TOK_RPAREN, ")", line}); break;
            case '{': tokens.push_back({TOK_LBRACE, "{", line}); break;
            case '}': tokens.push_back({TOK_RBRACE, "}", line}); break;
            case '<': tokens.push_back({TOK_LT, "<", line}); break;
            case '>': tokens.push_back({TOK_GT, ">", line}); break;
            default:
                tokens.push_back({TOK_UNKNOWN, std::string(1, peek()), line});
                // consume unknown char to avoid infinite loop
                get();
                break;
        }
    }
    tokens.push_back({TOK_END, "", line});
    return tokens;
}
