#ifndef PARSER_H       
#define PARSER_H

#include "scanner.h"    // Incluye la definición del escáner (provee tokens al parser)
#include "ast.h"        // Incluye las definiciones para construir el Árbol de Sintaxis Abstracta (AST)

class Parser {
private:
    Scanner* scanner;       // Puntero al escáner, de donde se leen los tokens
    Token *current, *previous; // Punteros al token actual y al anterior
    bool match(Token::Type ttype);   // Verifica si el token actual coincide con un tipo esperado y avanza si es así
    bool check(Token::Type ttype);   // Comprueba si el token actual es de cierto tipo, sin avanzar
    bool checkNext(Token::Type ttype); // Check next token (simplified)
    bool advance();                  // Avanza al siguiente token
    bool isAtEnd();                  // Comprueba si ya se llegó al final de la entrada
    Token* consume(Token::Type ttype, const string& message); // Consume token or throw error
    TypeNode* parseType();           // Parse a type (primitive or alias)
public:
    Parser(Scanner* scanner);       
    Program* parseProgram();
    TypeAliasDec* parseTypeAlias();
    FunDec* parseFunDec();
    Body* parseBody();
    VarDec* parseVarDec();           // Rust-style: let [mut] ident : Type [= exp];
    Stm* parseStm();
    Exp* parseExp();                 // Entry point for expressions
    Exp* parseCondExp();             // Conditional (ternary)
    Exp* parseOrExp();               // ||
    Exp* parseAndExp();              // &&
    Exp* parseEqExp();               // ==, !=
    Exp* parseRelExp();              // <, <=, >, >=
    Exp* parseAddExp();              // +, -
    Exp* parseMulExp();              // *, /, %
    Exp* parseUnaryExp();            // !, -
    Exp* parsePrimary();             // Primary expressions
    // Legacy methods (for compatibility)
    Exp* parseCE();
    Exp* parseBE();
    Exp* parseE();
    Exp* parseT();
    Exp* parseF();
};

#endif // PARSER_H      