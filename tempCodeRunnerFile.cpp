#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>

#include "lexer.h"
#include "parser.h"
#include "codegen.h"

int main() {
    std::ifstream in("program.txt");
    if (!in.is_open()) {
        std::cerr << "Error: could not open program.txt\n";
        return 1;
    }
    std::stringstream buf;
    buf << in.rdbuf();
    std::string source = buf.str();

    // Lex
    Lexer lexer(source);
    std::vector<Token> tokens;
    try {
        tokens = lexer.tokenize();
    } catch (const std::exception &e) {
        std::cerr << "Lexing error: " << e.what() << "\n";
        return 1;
    }

    // Parse
    Parser parser(tokens);
    std::unique_ptr<Block> program;
    try {
        program = parser.parseProgram();
    } catch (const std::exception &e) {
        std::cerr << "Parsing error: " << e.what() << "\n";
        return 1;
    }

    // Codegen
    CodeGen cg;
    std::string cpp = cg.generate(*program);

    std::ofstream out("output.cpp");
    if (!out.is_open()) {
        std::cerr << "Error: cannot write output.cpp\n";
        return 1;
    }
    out << cpp;
    out.close();

    std::cout << "Generated output.cpp\n";

    // Compile to native executable (requires g++)
#ifdef _WIN32
    // On Windows, user may need MinGW or similar. Adjust command if needed.
    std::string compileCmd = "g++ output.cpp -O2 -std=c++17 -o output.exe";
    std::string runCmd = "output.exe";
#else
    std::string compileCmd = "g++ output.cpp -O2 -std=c++17 -o output";
    std::string runCmd = "./output";
#endif

    std::cout << "Compiling with: " << compileCmd << "\n";
    int c = system(compileCmd.c_str());
    if (c != 0) {
        std::cerr << "Compilation failed (exit code " << c << ").\n";
        return 1;
    }
    std::cout << "Running produced executable:\n\n";
    int r = system(runCmd.c_str());
    if (r != 0) {
        std::cerr << "\nProgram exited with code " << r << "\n";
    }
    return 0;
}
