#include <iostream>
#include "token.h"

using namespace std;

// -----------------------------
// Constructores
// -----------------------------

Token::Token(Type type) 
    : type(type), lexeme(""), intValue(0), floatValue(0.0) { }

Token::Token(Type type, char c) 
    : type(type), lexeme(string(1, c)), intValue(0), floatValue(0.0) { }

Token::Token(Type type, const string& source, int first, int last) 
    : type(type), lexeme(source.substr(first, last)), intValue(0), floatValue(0.0) {
    // Try to parse as integer or float if it's a numeric token
    if (type == INT_LITERAL || type == NUM) {
        intValue = stoll(lexeme);
    } else if (type == FLOAT_LITERAL) {
        floatValue = stod(lexeme);
    }
}

Token::Token(Type type, long long intValue)
    : type(type), lexeme(to_string(intValue)), intValue(intValue), floatValue(0.0) { }

Token::Token(Type type, double floatValue)
    : type(type), lexeme(to_string(floatValue)), intValue(0), floatValue(floatValue) { }

// -----------------------------
// Sobrecarga de operador <<
// -----------------------------

// Para Token por referencia
ostream& operator<<(ostream& outs, const Token& tok) {
    switch (tok.type) {
        case Token::LEFT_PAREN:    outs << "TOKEN(LEFT_PAREN, \"" << tok.lexeme << "\")"; break;
        case Token::RIGHT_PAREN:   outs << "TOKEN(RIGHT_PAREN, \"" << tok.lexeme << "\")"; break;
        case Token::LEFT_BRACE:    outs << "TOKEN(LEFT_BRACE, \"" << tok.lexeme << "\")"; break;
        case Token::RIGHT_BRACE:   outs << "TOKEN(RIGHT_BRACE, \"" << tok.lexeme << "\")"; break;
        case Token::COMMA:         outs << "TOKEN(COMMA, \"" << tok.lexeme << "\")"; break;
        case Token::SEMICOLON:     outs << "TOKEN(SEMICOLON, \"" << tok.lexeme << "\")"; break;
        case Token::ARROW:         outs << "TOKEN(ARROW, \"" << tok.lexeme << "\")"; break;
        case Token::PLUS:          outs << "TOKEN(PLUS, \"" << tok.lexeme << "\")"; break;
        case Token::MINUS:         outs << "TOKEN(MINUS, \"" << tok.lexeme << "\")"; break;
        case Token::STAR:          outs << "TOKEN(STAR, \"" << tok.lexeme << "\")"; break;
        case Token::SLASH:         outs << "TOKEN(SLASH, \"" << tok.lexeme << "\")"; break;
        case Token::PERCENT:       outs << "TOKEN(PERCENT, \"" << tok.lexeme << "\")"; break;
        case Token::EQUAL:         outs << "TOKEN(EQUAL, \"" << tok.lexeme << "\")"; break;
        case Token::EQUAL_EQUAL:   outs << "TOKEN(EQUAL_EQUAL, \"" << tok.lexeme << "\")"; break;
        case Token::BANG:          outs << "TOKEN(BANG, \"" << tok.lexeme << "\")"; break;
        case Token::BANG_EQUAL:    outs << "TOKEN(BANG_EQUAL, \"" << tok.lexeme << "\")"; break;
        case Token::LESS:          outs << "TOKEN(LESS, \"" << tok.lexeme << "\")"; break;
        case Token::LESS_EQUAL:    outs << "TOKEN(LESS_EQUAL, \"" << tok.lexeme << "\")"; break;
        case Token::GREATER:       outs << "TOKEN(GREATER, \"" << tok.lexeme << "\")"; break;
        case Token::GREATER_EQUAL: outs << "TOKEN(GREATER_EQUAL, \"" << tok.lexeme << "\")"; break;
        case Token::AND_AND:       outs << "TOKEN(AND_AND, \"" << tok.lexeme << "\")"; break;
        case Token::OR_OR:         outs << "TOKEN(OR_OR, \"" << tok.lexeme << "\")"; break;
        case Token::QUESTION:      outs << "TOKEN(QUESTION, \"" << tok.lexeme << "\")"; break;
        case Token::COLON:         outs << "TOKEN(COLON, \"" << tok.lexeme << "\")"; break;
        case Token::IDENT:         outs << "TOKEN(IDENT, \"" << tok.lexeme << "\")"; break;
        case Token::INT_LITERAL:   outs << "TOKEN(INT_LITERAL, \"" << tok.lexeme << "\")"; break;
        case Token::FLOAT_LITERAL: outs << "TOKEN(FLOAT_LITERAL, \"" << tok.lexeme << "\")"; break;
        case Token::FN:            outs << "TOKEN(FN, \"" << tok.lexeme << "\")"; break;
        case Token::LET:           outs << "TOKEN(LET, \"" << tok.lexeme << "\")"; break;
        case Token::MUT:           outs << "TOKEN(MUT, \"" << tok.lexeme << "\")"; break;
        case Token::IF:            outs << "TOKEN(IF, \"" << tok.lexeme << "\")"; break;
        case Token::ELSE:          outs << "TOKEN(ELSE, \"" << tok.lexeme << "\")"; break;
        case Token::WHILE:         outs << "TOKEN(WHILE, \"" << tok.lexeme << "\")"; break;
        case Token::RETURN:        outs << "TOKEN(RETURN, \"" << tok.lexeme << "\")"; break;
        case Token::I32:           outs << "TOKEN(I32, \"" << tok.lexeme << "\")"; break;
        case Token::U32:           outs << "TOKEN(U32, \"" << tok.lexeme << "\")"; break;
        case Token::I64:           outs << "TOKEN(I64, \"" << tok.lexeme << "\")"; break;
        case Token::F32:           outs << "TOKEN(F32, \"" << tok.lexeme << "\")"; break;
        case Token::BOOL:          outs << "TOKEN(BOOL, \"" << tok.lexeme << "\")"; break;
        case Token::TRUE:          outs << "TOKEN(TRUE, \"" << tok.lexeme << "\")"; break;
        case Token::FALSE:         outs << "TOKEN(FALSE, \"" << tok.lexeme << "\")"; break;
        case Token::TYPE:          outs << "TOKEN(TYPE, \"" << tok.lexeme << "\")"; break;
        case Token::END:           outs << "TOKEN(END)"; break;
        case Token::ERR:           outs << "TOKEN(ERR, \"" << tok.lexeme << "\")"; break;
        // Legacy tokens
        case Token::NUM:           outs << "TOKEN(NUM, \"" << tok.lexeme << "\")"; break;
        case Token::ID:            outs << "TOKEN(ID, \"" << tok.lexeme << "\")"; break;
        case Token::LPAREN:        outs << "TOKEN(LPAREN, \"" << tok.lexeme << "\")"; break;
        case Token::RPAREN:        outs << "TOKEN(RPAREN, \"" << tok.lexeme << "\")"; break;
        case Token::SEMICOL:       outs << "TOKEN(SEMICOL, \"" << tok.lexeme << "\")"; break;
        case Token::ASSIGN:        outs << "TOKEN(ASSIGN, \"" << tok.lexeme << "\")"; break;
        case Token::COMA:          outs << "TOKEN(COMA, \"" << tok.lexeme << "\")"; break;
    }
    return outs;
}

// Para Token puntero
ostream& operator<<(ostream& outs, const Token* tok) {
    if (!tok) return outs << "TOKEN(NULL)";
    return outs << *tok;  // delega al otro
}