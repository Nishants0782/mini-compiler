#include "codegen.h"
#include <sstream>

std::string CodeGen::indent(int level) {
    return std::string(level * 4, ' ');
}

std::string CodeGen::generate(const Block &program) {
    std::ostringstream out;
    out << "#include <iostream>\n\nint main() {\n";
    // generate body
    for (const auto &st : program.statements) {
        out << genStmt(st.get());
    }
    out << "    return 0;\n}\n";
    return out.str();
}

std::string CodeGen::genStmt(const Stmt *s) {
    std::ostringstream out;
    // Declaration
    if (auto d = dynamic_cast<const Decl*>(s)) {
        out << "    int " << d->name << " = " << genExpr(d->init.get()) << ";\n";
    }
    // Assignment
    else if (auto a = dynamic_cast<const Assign*>(s)) {
        out << "    " << a->name << " = " << genExpr(a->value.get()) << ";\n";
    }
    // Print
    else if (auto p = dynamic_cast<const Print*>(s)) {
        out << "    std::cout << (" << genExpr(p->expr.get()) << ") << std::endl;\n";
    }
    // If
    else if (auto i = dynamic_cast<const IfStmt*>(s)) {
        out << "    if (" << genExpr(i->cond.get()) << ") {\n";
        for (const auto &st : i->thenBlock->statements) out << "        " << genStmt(st.get());
        out << "    }";
        if (i->elseBlock) {
            out << " else {\n";
            for (const auto &st : i->elseBlock->statements) out << "        " << genStmt(st.get());
            out << "    }";
        }
        out << "\n";
    }
    // While
    else if (auto w = dynamic_cast<const WhileStmt*>(s)) {
        out << "    while (" << genExpr(w->cond.get()) << ") {\n";
        for (const auto &st : w->body->statements) out << "        " << genStmt(st.get());
        out << "    }\n";
    }
    // Block as a statement (rare at top-level in our AST, but handle)
    else if (auto b = dynamic_cast<const Block*>(s)) {
        out << "    {\n";
        for (const auto &st : b->statements) out << genStmt(st.get());
        out << "    }\n";
    }
    else {
        // unknown
    }
    return out.str();
}

std::string CodeGen::genExpr(const Expr *e) {
    if (auto n = dynamic_cast<const NumberExpr*>(e)) {
        return std::to_string(n->value);
    }
    else if (auto v = dynamic_cast<const VarExpr*>(e)) {
        return v->name;
    }
    else if (auto b = dynamic_cast<const BinaryExpr*>(e)) {
        return "(" + genExpr(b->left.get()) + " " + b->op + " " + genExpr(b->right.get()) + ")";
    }
    return "0";
}
