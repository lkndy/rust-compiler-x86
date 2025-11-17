#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <ostream>

using namespace std;

class Token {
public:
    // Tipos de token
    enum Type {
        // Punctuation
        LEFT_PAREN,     // (
        RIGHT_PAREN,    // )
        LEFT_BRACE,     // {
        RIGHT_BRACE,    // }
        COMMA,          // ,
        SEMICOLON,      // ;
        ARROW,          // ->
        
        // Operators
        PLUS,           // +
        MINUS,          // -
        STAR,           // *
        SLASH,          // /
        PERCENT,        // %
        EQUAL,          // =
        EQUAL_EQUAL,    // ==
        BANG,           // !
        BANG_EQUAL,     // !=
        LESS,           // <
        LESS_EQUAL,     // <=
        GREATER,        // >
        GREATER_EQUAL,  // >=
        AND_AND,        // &&
        OR_OR,          // ||
        QUESTION,       // ?
        COLON,          // :
        
        // Literals & identifiers
        IDENT,          // Identifier
        INT_LITERAL,    // Integer literal
        FLOAT_LITERAL,  // Float literal
        
        // Keywords
        FN,             // fn
        LET,            // let
        MUT,            // mut
        IF,             // if
        ELSE,           // else
        WHILE,          // while
        RETURN,         // return
        I32,            // i32
        U32,            // u32
        I64,            // i64
        F32,            // f32
        BOOL,           // bool
        TRUE,           // true
        FALSE,          // false
        TYPE,           // type (for type aliases)
        
        // Legacy tokens (for compatibility with old C-like syntax)
        NUM,            // Legacy number token
        ERR,            // Error
        END,            // End of file
        ID,             // Legacy ID token
        LPAREN,         // Legacy (
        RPAREN,         // Legacy )
        SEMICOL,        // Legacy ;
        ASSIGN,         // Legacy =
        COMA,           // Legacy ,
        VAR,            // Legacy var
        FUN,            // Legacy fun
        ENDFUN,         // Legacy endfun
        THEN,           // Legacy then
        DO,             // Legacy do
        ENDIF,          // Legacy endif
        ENDWHILE,       // Legacy endwhile
        PRINT,          // Legacy print
        SQRT,           // Legacy sqrt
        POW             // Legacy **
    };

    // Atributos
    Type type;
    string lexeme;      // Renamed from text to lexeme (as per plan)
    long long intValue;  // For INT_LITERAL
    double floatValue;   // For FLOAT_LITERAL

    // Constructores
    Token(Type type);
    Token(Type type, char c);
    Token(Type type, const string& source, int first, int last);
    Token(Type type, long long intValue);
    Token(Type type, double floatValue);

    // Sobrecarga de operadores de salida
    friend ostream& operator<<(ostream& outs, const Token& tok);
    friend ostream& operator<<(ostream& outs, const Token* tok);
};

#endif // TOKEN_H