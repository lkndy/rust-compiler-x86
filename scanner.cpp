#include <iostream>
#include <cstring>
#include <fstream>
#include "token.h"
#include "scanner.h"

using namespace std;

// -----------------------------
// Constructor
// -----------------------------
Scanner::Scanner(const char* s): input(s), first(0), current(0) { 
    }

// -----------------------------
// Función auxiliar
// -----------------------------

bool is_white_space(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

// -----------------------------
// nextToken: obtiene el siguiente token
// -----------------------------


Token* Scanner::nextToken() {
    // Skip whitespace
    while (current < input.length() && is_white_space(input[current])) 
        current++;

    // Skip comments (// until end of line)
    if (current < input.length() - 1 && input[current] == '/' && input[current + 1] == '/') {
        while (current < input.length() && input[current] != '\n') 
            current++;
        // Recursively get next token after comment
        return nextToken();
    }

    // End of input
    if (current >= input.length()) 
        return new Token(Token::END);

    char c = input[current];
    first = current;

    // Numbers (integer or float)
    if (isdigit(c)) {
        current++;
        bool hasDot = false;
        while (current < input.length() && (isdigit(input[current]) || input[current] == '.')) {
            if (input[current] == '.') {
                if (hasDot) break; // Already has a dot, stop
                hasDot = true;
            }
            current++;
        }
        string lexeme = input.substr(first, current - first);
        if (hasDot) {
            return new Token(Token::FLOAT_LITERAL, input, first, current - first);
        } else {
            return new Token(Token::INT_LITERAL, input, first, current - first);
        }
    }
    
    // Identifiers and keywords
    if (isalpha(c) || c == '_') {
        current++;
        while (current < input.length() && (isalnum(input[current]) || input[current] == '_'))
            current++;
        string lexeme = input.substr(first, current - first);
        
        // Rust keywords
        if (lexeme == "fn") return new Token(Token::FN, input, first, current - first);
        else if (lexeme == "let") return new Token(Token::LET, input, first, current - first);
        else if (lexeme == "mut") return new Token(Token::MUT, input, first, current - first);
        else if (lexeme == "if") return new Token(Token::IF, input, first, current - first);
        else if (lexeme == "else") return new Token(Token::ELSE, input, first, current - first);
        else if (lexeme == "while") return new Token(Token::WHILE, input, first, current - first);
        else if (lexeme == "return") return new Token(Token::RETURN, input, first, current - first);
        else if (lexeme == "i32") return new Token(Token::I32, input, first, current - first);
        else if (lexeme == "u32") return new Token(Token::U32, input, first, current - first);
        else if (lexeme == "i64") return new Token(Token::I64, input, first, current - first);
        else if (lexeme == "f32") return new Token(Token::F32, input, first, current - first);
        else if (lexeme == "bool") return new Token(Token::BOOL, input, first, current - first);
        else if (lexeme == "true") return new Token(Token::TRUE, input, first, current - first);
        else if (lexeme == "false") return new Token(Token::FALSE, input, first, current - first);
        else if (lexeme == "type") return new Token(Token::TYPE, input, first, current - first);
        // Legacy keywords
        else if (lexeme == "var") return new Token(Token::VAR, input, first, current - first);
        else if (lexeme == "fun") return new Token(Token::FUN, input, first, current - first);
        else if (lexeme == "endfun") return new Token(Token::ENDFUN, input, first, current - first);
        else if (lexeme == "then") return new Token(Token::THEN, input, first, current - first);
        else if (lexeme == "do") return new Token(Token::DO, input, first, current - first);
        else if (lexeme == "endif") return new Token(Token::ENDIF, input, first, current - first);
        else if (lexeme == "endwhile") return new Token(Token::ENDWHILE, input, first, current - first);
        else if (lexeme == "print") return new Token(Token::PRINT, input, first, current - first);
        else if (lexeme == "sqrt") return new Token(Token::SQRT, input, first, current - first);
        
        // Identifier
        return new Token(Token::IDENT, input, first, current - first);
    }
    
    // Operators and punctuation
    switch (c) {
        case '(': current++; return new Token(Token::LEFT_PAREN, c);
        case ')': current++; return new Token(Token::RIGHT_PAREN, c);
        case '{': current++; return new Token(Token::LEFT_BRACE, c);
        case '}': current++; return new Token(Token::RIGHT_BRACE, c);
        case ',': current++; return new Token(Token::COMMA, c);
        case ';': current++; return new Token(Token::SEMICOLON, c);
        case '+': current++; return new Token(Token::PLUS, c);
        case '%': current++; return new Token(Token::PERCENT, c);
        case '?': current++; return new Token(Token::QUESTION, c);
        case ':': current++; return new Token(Token::COLON, c);
        case '!': 
            current++;
            if (current < input.length() && input[current] == '=') {
                current++;
                return new Token(Token::BANG_EQUAL, input, first, current - first);
            }
            return new Token(Token::BANG, '!');
        case '=':
            current++;
            if (current < input.length() && input[current] == '=') {
                current++;
                return new Token(Token::EQUAL_EQUAL, input, first, current - first);
            }
            return new Token(Token::EQUAL, '=');
        case '<':
            current++;
            if (current < input.length() && input[current] == '=') {
                current++;
                return new Token(Token::LESS_EQUAL, input, first, current - first);
            }
            return new Token(Token::LESS, '<');
        case '>':
            current++;
            if (current < input.length() && input[current] == '=') {
                current++;
                return new Token(Token::GREATER_EQUAL, input, first, current - first);
            }
            return new Token(Token::GREATER, '>');
        case '&':
            current++;
            if (current < input.length() && input[current] == '&') {
                current++;
                return new Token(Token::AND_AND, input, first, current - first);
            }
            return new Token(Token::ERR, '&');
        case '|':
            current++;
            if (current < input.length() && input[current] == '|') {
                current++;
                return new Token(Token::OR_OR, input, first, current - first);
            }
            return new Token(Token::ERR, '|');
        case '-':
            current++;
            if (current < input.length() && input[current] == '>') {
                current++;
                return new Token(Token::ARROW, input, first, current - first);
            }
            return new Token(Token::MINUS, '-');
        case '/':
            current++;
            // Check for legacy ** (shouldn't happen after // check, but just in case)
            return new Token(Token::SLASH, '/');
        case '*':
            current++;
            if (current < input.length() && input[current] == '*') {
                current++;
                return new Token(Token::POW, input, first, current - first);
            }
            return new Token(Token::STAR, '*');
        default:
            Token* err = new Token(Token::ERR, c);
            current++;
            return err;
    }
}




// -----------------------------
// Destructor
// -----------------------------
Scanner::~Scanner() { }

// -----------------------------
// Función de prueba
// -----------------------------

int ejecutar_scanner(Scanner* scanner, const string& InputFile) {
    Token* tok;

    // Crear nombre para archivo de salida
    string OutputFileName = InputFile;
    size_t pos = OutputFileName.find_last_of(".");
    if (pos != string::npos) {
        OutputFileName = OutputFileName.substr(0, pos);
    }
    OutputFileName += "_tokens.txt";

    ofstream outFile(OutputFileName);
    if (!outFile.is_open()) {
        cerr << "Error: no se pudo abrir el archivo " << OutputFileName << endl;
        return 0;
    }

    outFile << "Scanner\n" << endl;

    while (true) {
        tok = scanner->nextToken();

        if (tok->type == Token::END) {
            outFile << *tok << endl;
            delete tok;
            outFile << "\nScanner exitoso" << endl << endl;
            outFile.close();
            return 0;
        }

        if (tok->type == Token::ERR) {
            outFile << *tok << endl;
            delete tok;
            outFile << "Caracter invalido" << endl << endl;
            outFile << "Scanner no exitoso" << endl << endl;
            outFile.close();
            return 0;
        }

        outFile << *tok << endl;
        delete tok;
    }
}
