#pragma once
#include <string>
#include <memory>
#include <vector>

// Forward declarations
struct Expr;
struct Stmt;
struct Block;

using ExprPtr = std::unique_ptr<Expr>;
using StmtPtr = std::unique_ptr<Stmt>;

// ==================== Base Nodes ====================
struct Stmt {
    virtual ~Stmt() = default;
};

struct Expr {
    virtual ~Expr() = default;
};

// ==================== Block ====================
struct Block : Stmt {
    std::vector<StmtPtr> statements;
};

// ==================== Statements ====================
struct Decl : Stmt {
    std::string name;
    ExprPtr init;

    Decl(std::string n, ExprPtr i)
        : name(std::move(n)), init(std::move(i)) {}
};

struct Assign : Stmt {
    std::string name;
    ExprPtr value;

    Assign(std::string n, ExprPtr v)
        : name(std::move(n)), value(std::move(v)) {}
};

struct Print : Stmt {
    ExprPtr expr;

    Print(ExprPtr e)
        : expr(std::move(e)) {}
};

struct IfStmt : Stmt {
    ExprPtr cond;
    std::unique_ptr<Block> thenBlock;
    std::unique_ptr<Block> elseBlock;

    IfStmt(ExprPtr c, std::unique_ptr<Block> t, std::unique_ptr<Block> e)
        : cond(std::move(c)), thenBlock(std::move(t)), elseBlock(std::move(e)) {}
};

struct WhileStmt : Stmt {
    ExprPtr cond;
    std::unique_ptr<Block> body;

    WhileStmt(ExprPtr c, std::unique_ptr<Block> b)
        : cond(std::move(c)), body(std::move(b)) {}
};

// ==================== Expressions ====================
struct NumberExpr : Expr {
    int value;

    NumberExpr(int v) : value(v) {}
};

struct VarExpr : Expr {
    std::string name;

    VarExpr(std::string n) : name(std::move(n)) {}
};

struct BinaryExpr : Expr {
    std::string op;
    ExprPtr left;
    ExprPtr right;

    BinaryExpr(std::string o, ExprPtr l, ExprPtr r)
        : op(std::move(o)), left(std::move(l)), right(std::move(r)) {}
};
