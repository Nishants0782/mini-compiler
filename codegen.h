#ifndef CODEGEN_H
#define CODEGEN_H

#include <string>
#include "ast.h"

class CodeGen {
public:
    std::string generate(const Block &program); // returns full C++ source
private:
    std::string genStmt(const Stmt *s);
    std::string genExpr(const Expr *e);
    std::string indent(int level);
};

#endif
