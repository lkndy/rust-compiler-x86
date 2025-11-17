#include<iostream>
#include "token.h"
#include "scanner.h"
#include "ast.h"
#include "parser.h"

using namespace std;

// =============================
// Métodos de la clase Parser
// =============================

Parser::Parser(Scanner* sc) : scanner(sc) {
    previous = nullptr;
    current = scanner->nextToken();
    if (current->type == Token::ERR) {
        throw runtime_error("Error léxico");
    }
}

bool Parser::match(Token::Type ttype) {
    if (check(ttype)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(Token::Type ttype) {
    if (isAtEnd()) return false;
    return current->type == ttype;
}

bool Parser::advance() {
    if (!isAtEnd()) {
        Token* temp = current;
        if (previous) delete previous;
        current = scanner->nextToken();
        previous = temp;

        if (check(Token::ERR)) {
            throw runtime_error("Error lexico");
        }
        return true;
    }
    return false;
}

bool Parser::isAtEnd() {
    return (current->type == Token::END);
}

bool Parser::checkNext(Token::Type ttype) {
    // Simplified - just return false. We'll use context-based parsing instead
    return false;
}

Token* Parser::consume(Token::Type ttype, const string& message) {
    if (check(ttype)) {
        advance();
        return previous;
    }
    throw runtime_error(message);
}

TypeNode* Parser::parseType() {
    if (match(Token::I32)) {
        return new TypeNode("i32");
    } else if (match(Token::U32)) {
        return new TypeNode("u32");
    } else if (match(Token::I64)) {
        return new TypeNode("i64");
    } else if (match(Token::F32)) {
        return new TypeNode("f32");
    } else if (match(Token::BOOL)) {
        return new TypeNode("bool");
    } else if (check(Token::IDENT)) {
        Token* ident = consume(Token::IDENT, "Expected type name");
        return new TypeNode(ident->lexeme);
    } else {
        throw runtime_error("Expected type");
    }
}


// =============================
// Reglas gramaticales
// =============================

Program* Parser::parseProgram() {
    Program* p = new Program();
    
    while (!isAtEnd()) {
        if (match(Token::TYPE)) {
            p->typeAliases.push_back(parseTypeAlias());
        } else if (check(Token::FN) || check(Token::FUN)) {
            p->functions.push_back(parseFunDec());
        } else if (check(Token::LET) || check(Token::VAR)) {
            p->globalVars.push_back(parseVarDec());
        } else {
            // Legacy support
            if (check(Token::VAR)) {
                p->vdlist.push_back(parseVarDec());
                while(match(Token::SEMICOL) || match(Token::SEMICOLON)) {
                    if(check(Token::VAR)) {
                        p->vdlist.push_back(parseVarDec());
                    } else {
                        break;
                    }
                }
            }
            if (check(Token::FUN)) {
                p->fdlist.push_back(parseFunDec());
                while(check(Token::FUN)){
                    p->fdlist.push_back(parseFunDec());
                }
            }
            break;
        }
    }
    
    cout << "Parser exitoso" << endl;
    return p;
}

TypeAliasDec* Parser::parseTypeAlias() {
    // Already consumed "type"
    Token* nameTok = consume(Token::IDENT, "Expected alias name");
    consume(Token::EQUAL, "Expected '=' after alias name");
    TypeNode* underlying = parseType();
    consume(Token::SEMICOLON, "Expected ';' after type alias");
    return new TypeAliasDec(nameTok->lexeme, underlying);
}

VarDec* Parser::parseVarDec(){
    // Rust-style: let [mut] ident : Type [= exp];
    bool isMut = false;
    
    // Check if legacy VAR token or Rust LET
    if (match(Token::VAR)) {
        // Legacy format
        VarDec* vd = new VarDec();
        Token* typeTok = consume(Token::ID, "Expected type");
        vd->type = new TypeNode(typeTok->lexeme);
        Token* nameTok = consume(Token::ID, "Expected variable name");
        vd->name = nameTok->lexeme;
        while(match(Token::COMA) || match(Token::COMMA)) {
            nameTok = consume(Token::ID, "Expected variable name");
            // For legacy, we only use the first one
        }
        return vd;
    }
    
    // Rust-style
    consume(Token::LET, "Expected 'let'");
    
    if (match(Token::MUT)) {
        isMut = true;
    }
    
    Token* nameTok = consume(Token::IDENT, "Expected variable name");
    consume(Token::COLON, "Expected ':' after variable name");
    TypeNode* type = parseType();
    
    Exp* init = nullptr;
    if (match(Token::EQUAL)) {
        init = parseExp();
    }
    
    consume(Token::SEMICOLON, "Expected ';' after variable declaration");
    
    return new VarDec(nameTok->lexeme, isMut, type, init);
}

FunDec *Parser::parseFunDec() {
    FunDec* fd = new FunDec();
    
    // Check for legacy FUN token or Rust FN
    if (check(Token::FUN)) {
        // Legacy format
        match(Token::FUN);
        Token* typeTok = consume(Token::ID, "Expected return type");
        Token* nameTok = consume(Token::ID, "Expected function name");
        string funcName = nameTok->lexeme.empty() ? "" : nameTok->lexeme;
        string retType = typeTok->lexeme.empty() ? "" : typeTok->lexeme;
        fd->nombre = funcName;
        fd->returnType = new TypeNode(retType);
        match(Token::LPAREN);
        match(Token::LEFT_PAREN);  // Try both
        
        if(check(Token::ID)) {
            while(match(Token::ID)) {
                string paramType = previous->lexeme.empty() ? "" : previous->lexeme;
                Token* paramName = consume(Token::ID, "Expected parameter name");
                string paramNameStr = paramName->lexeme.empty() ? "" : paramName->lexeme;
                VarDec* param = new VarDec(paramNameStr, false, new TypeNode(paramType));
                fd->params.push_back(param);
                if (!match(Token::COMA) && !match(Token::COMMA)) break;
            }
        }
        
        match(Token::RPAREN);
        match(Token::RIGHT_PAREN);  // Try both
        fd->cuerpo = parseBody();
        match(Token::ENDFUN);
        return fd;
    }
    
    // Rust-style: fn ident(params) [-> Type] { body }
    if (check(Token::FN)) {
        match(Token::FN);
        Token* nameTok = consume(Token::IDENT, "Expected function name");
        fd->nombre = nameTok->lexeme;
        
        consume(Token::LEFT_PAREN, "Expected '('");
        
        // Parse parameters: ident : Type {, ident : Type}
        if (!check(Token::RIGHT_PAREN)) {
            do {
                Token* paramName = consume(Token::IDENT, "Expected parameter name");
                consume(Token::COLON, "Expected ':' after parameter name");
                TypeNode* paramType = parseType();
                VarDec* param = new VarDec(paramName->lexeme, false, paramType);
                fd->params.push_back(param);
            } while (match(Token::COMMA));
        }
        
        consume(Token::RIGHT_PAREN, "Expected ')'");
        
        // Optional return type
        if (match(Token::ARROW)) {
            fd->returnType = parseType();
        }
        
        fd->cuerpo = parseBody();
        
        return fd;
    }
    
    // Should not reach here if FUN was matched
    throw runtime_error("Unexpected token in function declaration");
}



Body* Parser::parseBody(){
    Body* b = new Body();
    
    // Check for legacy format or Rust { }
    if (match(Token::LEFT_BRACE)) {
        // Rust-style block
        while (!check(Token::RIGHT_BRACE) && !isAtEnd()) {
            if (check(Token::LET)) {
                b->declarations.push_back(parseVarDec());
            } else {
                b->StmList.push_back(parseStm());
            }
        }
        consume(Token::RIGHT_BRACE, "Expected '}'");
        return b;
    }
    
    // Legacy format (no braces)
    if(check(Token::VAR)) {
        b->declarations.push_back(parseVarDec());
        while(match(Token::SEMICOL) || match(Token::SEMICOLON)) {
            if(check(Token::VAR) || check(Token::LET)) {
                b->declarations.push_back(parseVarDec());
            } else {
                break;
            }
        }
    }
    
    if (!isAtEnd() && !check(Token::ENDFUN) && !check(Token::ENDIF) && !check(Token::ENDWHILE)) {
        b->StmList.push_back(parseStm());
        while((match(Token::SEMICOL) || match(Token::SEMICOLON)) && 
              !isAtEnd() && !check(Token::ENDFUN) && !check(Token::ENDIF) && !check(Token::ENDWHILE)) {
            b->StmList.push_back(parseStm());
        }
    }
    
    return b;
}

Stm* Parser::parseStm() {
    // Legacy print statement
    if (match(Token::PRINT)) {
        match(Token::LEFT_PAREN);
        match(Token::LPAREN);  // Try both
        Exp* e = parseExp();
        match(Token::RIGHT_PAREN);
        match(Token::RPAREN);  // Try both
        match(Token::SEMICOLON);
        match(Token::SEMICOL);  // Try both
        return new PrintStm(e);
    }
    
    // Assignment statement: ident = exp;
    if(check(Token::ID) || check(Token::IDENT)){
        string variable;
        Token::Type varType = current->type;
        if (match(Token::ID)) {
            variable = previous->lexeme;
        } else if (match(Token::IDENT)) {
            variable = previous->lexeme;
        }
        
        if (match(Token::ASSIGN) || match(Token::EQUAL)) {
            Exp* e = parseExp();
            match(Token::SEMICOLON);
            match(Token::SEMICOL);  // Try both
            return new AssignStm(variable, e);
        } else {
            // Not an assignment - backtrack and parse as expression statement
            // Create expression from the identifier we just consumed
            Exp* e = new IdExp(variable);
            match(Token::SEMICOLON);
            match(Token::SEMICOL);  // Try both
            return new PrintStm(e);
        }
    }
    
    // if statement
    if (match(Token::IF)) {
        // Rust-style: if (exp) { ... } [else { ... }]
        if (match(Token::LEFT_PAREN)) {
            Exp* e = parseExp();
            consume(Token::RIGHT_PAREN, "Expected ')' after if condition");
            Body* tb = parseBody();
            Body* fb = nullptr;
            if (match(Token::ELSE)) {
                fb = parseBody();
            }
            return new IfStm(e, tb, fb);
        }
        
        // Legacy format
        Exp* e = parseCE();
        if (!match(Token::THEN)) {
            throw runtime_error("Error: se esperaba 'then' después de la expresión.");
        }
        Body* tb = parseBody();
        Body* fb = nullptr;
        if (match(Token::ELSE)) {
            fb = parseBody();
        }
        if (!match(Token::ENDIF)) {
            throw runtime_error("Error: se esperaba 'endif' al final de la declaración de if.");
        }
        return new IfStm(e, tb, fb);
    }
    
    // while statement
    if (match(Token::WHILE)) {
        // Rust-style: while (exp) { ... }
        if (match(Token::LEFT_PAREN)) {
            Exp* e = parseExp();
            consume(Token::RIGHT_PAREN, "Expected ')' after while condition");
            Body* b = parseBody();
            return new WhileStm(e, b);
        }
        
        // Legacy format
        Exp* e = parseCE();
        if (!match(Token::DO)) {
            throw runtime_error("Error: se esperaba 'do' después de la expresión.");
        }
        Body* b = parseBody();
        if (!match(Token::ENDWHILE)) {
            throw runtime_error("Error: se esperaba 'endwhile' al final de la declaración.");
        }
        return new WhileStm(e, b);
    }
    
    // return statement
    if (match(Token::RETURN)) {
        ReturnStm* r = new ReturnStm();
        if (!check(Token::SEMICOLON) && !check(Token::SEMICOL) && !check(Token::RIGHT_BRACE)) {
            if (match(Token::LEFT_PAREN)) {
                r->e = parseExp();
                match(Token::RPAREN);
            } else {
                r->e = parseExp();
            }
        }
        match(Token::SEMICOLON);
        return r;
    }
    
    // Expression statement
    Exp* e = parseExp();
    match(Token::SEMICOLON);
    return new PrintStm(e);  // Treat expression statement as print
}

// New Rust-style expression parsing
Exp* Parser::parseExp() {
    return parseCondExp();
}

Exp* Parser::parseCondExp() {
    Exp* expr = parseOrExp();
    if (match(Token::QUESTION)) {
        Exp* thenExp = parseExp();
        consume(Token::COLON, "Expected ':' in conditional expression");
        Exp* elseExp = parseCondExp();
        expr = new CondExp(expr, thenExp, elseExp);
    }
    return expr;
}

Exp* Parser::parseOrExp() {
    Exp* expr = parseAndExp();
    while (match(Token::OR_OR)) {
        Exp* right = parseAndExp();
        expr = new BinaryExp(expr, right, OR_OR_OP);
    }
    return expr;
}

Exp* Parser::parseAndExp() {
    Exp* expr = parseEqExp();
    while (match(Token::AND_AND)) {
        Exp* right = parseEqExp();
        expr = new BinaryExp(expr, right, AND_AND_OP);
    }
    return expr;
}

Exp* Parser::parseEqExp() {
    Exp* expr = parseRelExp();
    while (match(Token::EQUAL_EQUAL) || match(Token::BANG_EQUAL)) {
        BinaryOp op = (previous->type == Token::EQUAL_EQUAL) ? EQUAL_EQUAL_OP : BANG_EQUAL_OP;
        Exp* right = parseRelExp();
        expr = new BinaryExp(expr, right, op);
    }
    return expr;
}

Exp* Parser::parseRelExp() {
    Exp* expr = parseAddExp();
    while (match(Token::LESS) || match(Token::LESS_EQUAL) || 
           match(Token::GREATER) || match(Token::GREATER_EQUAL)) {
        BinaryOp op;
        if (previous->type == Token::LESS) op = LESS_OP;
        else if (previous->type == Token::LESS_EQUAL) op = LESS_EQUAL_OP;
        else if (previous->type == Token::GREATER) op = GREATER_OP;
        else op = GREATER_EQUAL_OP;
        Exp* right = parseAddExp();
        expr = new BinaryExp(expr, right, op);
    }
    return expr;
}

Exp* Parser::parseAddExp() {
    Exp* expr = parseMulExp();
    while (match(Token::PLUS) || match(Token::MINUS)) {
        BinaryOp op = (previous->type == Token::PLUS) ? PLUS_OP : MINUS_OP;
        Exp* right = parseMulExp();
        expr = new BinaryExp(expr, right, op);
    }
    return expr;
}

Exp* Parser::parseMulExp() {
    Exp* expr = parseUnaryExp();
    while (match(Token::STAR) || match(Token::SLASH) || match(Token::PERCENT)) {
        BinaryOp op;
        if (previous->type == Token::STAR) op = MUL_OP;
        else if (previous->type == Token::SLASH) op = DIV_OP;
        else op = PERCENT_OP;
        Exp* right = parseUnaryExp();
        expr = new BinaryExp(expr, right, op);
    }
    return expr;
}

Exp* Parser::parseUnaryExp() {
    if (match(Token::BANG)) {
        Exp* expr = parseUnaryExp();
        return new UnaryExp(NOT_OP, expr);
    }
    if (match(Token::MINUS)) {
        Exp* expr = parseUnaryExp();
        return new UnaryExp(NEGATE_OP, expr);
    }
    return parsePrimary();
}

Exp* Parser::parsePrimary() {
    // Integer literal
    if (match(Token::INT_LITERAL) || match(Token::NUM)) {
        long long value = previous->intValue;
        if (value == 0 && !previous->lexeme.empty() && previous->lexeme != "0") {
            // Try parsing from lexeme
            value = stoll(previous->lexeme);
        }
        return new NumberExp(value);
    }
    
    // Float literal
    if (match(Token::FLOAT_LITERAL)) {
        double value = previous->floatValue;
        if (value == 0.0 && !previous->lexeme.empty()) {
            value = stod(previous->lexeme);
        }
        return new FloatExp(value);
    }
    
    // Boolean literals
    if (match(Token::TRUE)) {
        return new NumberExp(1);
    }
    if (match(Token::FALSE)) {
        return new NumberExp(0);
    }
    
    // Parenthesized expression
    if (match(Token::LEFT_PAREN) || match(Token::LPAREN)) {
        Exp* e = parseExp();
        match(Token::RIGHT_PAREN);
        match(Token::RPAREN);  // Try both
        return e;
    }
    
    // Identifier or function call (including print as function call)
    if (match(Token::IDENT) || match(Token::ID) || match(Token::PRINT)) {
        string nom = previous->lexeme;
        if (nom.empty() && previous->type == Token::PRINT) {
            nom = "print";  // PRINT token -> "print" identifier
        }
        if (check(Token::LEFT_PAREN) || check(Token::LPAREN)) {
            match(Token::LEFT_PAREN);
            match(Token::LPAREN);  // Try both
            FcallExp* fcall = new FcallExp();
            fcall->nombre = nom;
            if (!check(Token::RIGHT_PAREN) && !check(Token::RPAREN)) {
                fcall->argumentos.push_back(parseExp());
                while (match(Token::COMMA) || match(Token::COMA)) {
                    fcall->argumentos.push_back(parseExp());
                }
            }
            match(Token::RIGHT_PAREN);
            match(Token::RPAREN);  // Try both
            return fcall;
        } else {
            return new IdExp(nom);
        }
    }
    
    throw runtime_error("Error sintáctico en expresión");
}

// Legacy methods (for compatibility)
Exp* Parser::parseCE() {
    return parseCondExp();
}

Exp* Parser::parseBE() {
    return parseAddExp();
}

Exp* Parser::parseE() {
    return parseMulExp();
}

Exp* Parser::parseT() {
    return parseUnaryExp();
}

Exp* Parser::parseF() {
    return parsePrimary();
}
