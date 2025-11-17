#include "ast.h"
#include <iostream>

using namespace std;

// ------------------ Exp ------------------
Exp::~Exp() {}

string Exp::binopToChar(BinaryOp op) {
    switch (op) {
        case PLUS_OP:  return "+";
        case MINUS_OP: return "-";
        case MUL_OP:   return "*";
        case DIV_OP:   return "/";
        case PERCENT_OP: return "%";
        case EQUAL_EQUAL_OP: return "==";
        case BANG_EQUAL_OP: return "!=";
        case LESS_OP: return "<";
        case LESS_EQUAL_OP: return "<=";
        case GREATER_OP: return ">";
        case GREATER_EQUAL_OP: return ">=";
        case AND_AND_OP: return "&&";
        case OR_OR_OP: return "||";
        default:       return "?";
    }
}

// ------------------ TypeNode ------------------
TypeNode::TypeNode(const std::string& n) : name(n), kind(TypeKind::I32) {}

TypeNode::~TypeNode() {}

// ------------------ CondExp ------------------
CondExp::CondExp(Exp* c, Exp* t, Exp* e) : condition(c), thenExp(t), elseExp(e) {}

CondExp::~CondExp() {
    delete condition;
    delete thenExp;
    delete elseExp;
}

// ------------------ UnaryExp ------------------
UnaryExp::UnaryExp(UnaryOp o, Exp* e) : op(o), expr(e) {}

UnaryExp::~UnaryExp() {
    delete expr;
}

// ------------------ FloatExp ------------------
FloatExp::FloatExp(double v) : value(v) {}

FloatExp::~FloatExp() {}

// ------------------ BinaryExp ------------------
BinaryExp::BinaryExp(Exp* l, Exp* r, BinaryOp o)
    : left(l), right(r), op(o) {}

    
BinaryExp::~BinaryExp() {
    delete left;
    delete right;
}



// ------------------ NumberExp ------------------
NumberExp::NumberExp(long long v) : value(v) {}

NumberExp::~NumberExp() {}


// ------------------idExp ------------------
IdExp::IdExp(string v) : value(v) {}

IdExp::~IdExp() {}


Stm::~Stm(){}

PrintStm::~PrintStm(){}

AssignStm::~AssignStm(){}

IfStm::IfStm(Exp* c, Body* t, Body* e): condition(c), then(t), els(e) {}

WhileStm::WhileStm(Exp* c, Body* t): condition(c), b(t) {}


PrintStm::PrintStm(Exp* expresion){
    e=expresion;
}

AssignStm::AssignStm(string variable,Exp* expresion){
    id = variable;
    e = expresion;
}



VarDec::VarDec() : name(""), isMutable(false), type(nullptr), init(nullptr) {}

VarDec::VarDec(const string& n, bool mut, TypeNode* t, Exp* i) 
    : name(n), isMutable(mut), type(t), init(i) {}

VarDec::~VarDec() {
    if (type) delete type;
    if (init) delete init;
}

Body::Body(){
    declarations=list<VarDec*>();
    StmList=list<Stm*>();
}

Body::~Body(){}

// ------------------ TypeAliasDec ------------------
TypeAliasDec::TypeAliasDec(const string& a, TypeNode* u) : aliasName(a), underlying(u) {}

TypeAliasDec::~TypeAliasDec() {
    if (underlying) delete underlying;
}

// ------------------ FunDec ------------------
FunDec::FunDec() : nombre(""), returnType(nullptr), cuerpo(nullptr) {}

FunDec::~FunDec() {
    if (returnType) delete returnType;
    if (cuerpo) delete cuerpo;
    for (auto p : params) delete p;
}

// ------------------ Program ------------------
Program::Program() {}

Program::~Program() {
    for (auto ta : typeAliases) delete ta;
    for (auto vd : globalVars) delete vd;
    for (auto fd : functions) delete fd;
    for (auto vd : vdlist) delete vd;
    for (auto fd : fdlist) delete fd;
}


