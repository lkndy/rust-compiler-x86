#ifndef AST_H
#define AST_H

#include <string>
#include <list>
#include <ostream>
#include <vector>
using namespace std;

class Visitor;
class VarDec;
class TypeNode;

// Type system
enum class TypeKind { 
    I32,    // 32-bit signed integer
    U32,    // 32-bit unsigned integer
    I64,    // 64-bit signed integer
    F32,    // 32-bit float
    BOOL,   // boolean
    VOID    // void/unit type
};

// Type node - represents a type in the AST
class TypeNode {
public:
    std::string name;     // original name (e.g. "i32", "MyAlias")
    TypeKind kind;        // resolved primitive kind (set during type checking)
    TypeNode(const std::string& n);
    ~TypeNode();
    int accept(Visitor* visitor);
};

// Operadores binarios soportados
enum BinaryOp { 
    PLUS_OP, 
    MINUS_OP, 
    MUL_OP, 
    DIV_OP,
    PERCENT_OP,  // %
    EQUAL_EQUAL_OP,  // ==
    BANG_EQUAL_OP,   // !=
    LESS_OP,         // <
    LESS_EQUAL_OP,   // <=
    GREATER_OP,      // >
    GREATER_EQUAL_OP,// >=
    AND_AND_OP,      // &&
    OR_OR_OP,        // ||
    LE_OP            // Legacy <=
};

// Unary operators
enum UnaryOp {
    NEGATE_OP,  // -
    NOT_OP      // !
};

// Clase abstracta Exp
class Exp {
public:
    virtual int  accept(Visitor* visitor) = 0;
    virtual ~Exp() = 0;  // Destructor puro → clase abstracta
    static string binopToChar(BinaryOp op);  // Conversión operador → string
};

// Expresión binaria
class BinaryExp : public Exp {
public:
    Exp* left;
    Exp* right;
    BinaryOp op;
    int accept(Visitor* visitor);
    BinaryExp(Exp* l, Exp* r, BinaryOp op);
    ~BinaryExp();

};

// Expresión numérica entera
class NumberExp : public Exp {
public:
    long long value;
    int accept(Visitor* visitor);
    NumberExp(long long v);
    ~NumberExp();
};

// Expresión numérica flotante
class FloatExp : public Exp {
public:
    double value;
    int accept(Visitor* visitor);
    FloatExp(double v);
    ~FloatExp();
};

// Expresión unaria
class UnaryExp : public Exp {
public:
    UnaryOp op;
    Exp* expr;
    int accept(Visitor* visitor);
    UnaryExp(UnaryOp op, Exp* expr);
    ~UnaryExp();
};

// Expresión condicional (ternary)
class CondExp : public Exp {
public:
    Exp* condition;
    Exp* thenExp;
    Exp* elseExp;
    CondExp(Exp* c, Exp* t, Exp* e);
    int accept(Visitor* visitor);
    ~CondExp();
};

// Expresión numérica
class IdExp : public Exp {
public:
    string value;
    int accept(Visitor* visitor);
    IdExp(string v);
    ~IdExp();
};


class Stm{
public:
    virtual int accept(Visitor* visitor) = 0;
    virtual ~Stm() = 0;
};

class VarDec{
public:
    string name;          // Variable name
    bool isMutable;       // Whether variable is mutable
    TypeNode* type;       // Variable type
    Exp* init;            // Optional initialization expression
    // Legacy support
    list<string> vars;    // Legacy: list of variable names
    VarDec();
    VarDec(const string& n, bool mut, TypeNode* t, Exp* init = nullptr);
    int accept(Visitor* visitor);
    ~VarDec();
};


class Body{
public:
    list<Stm*> StmList;
    list<VarDec*> declarations;
    int accept(Visitor* visitor);
    Body();
    ~Body();
};




class IfStm: public Stm {
public:
    Exp* condition;
    Body* then;
    Body* els;
    IfStm(Exp* condition, Body* then, Body* els);
    int accept(Visitor* visitor);
    ~IfStm(){};
};

class WhileStm: public Stm {
public:
    Exp* condition;
    Body* b;
    WhileStm(Exp* condition, Body* b);
    int accept(Visitor* visitor);
    ~WhileStm(){};
};



class AssignStm: public Stm {
public:
    string id;
    Exp* e;
    AssignStm(string, Exp*);
    ~AssignStm();
    int accept(Visitor* visitor);
};

class PrintStm: public Stm {
public:
    Exp* e;
    PrintStm(Exp*);
    ~PrintStm();
    int accept(Visitor* visitor);
};






class ReturnStm: public Stm {
public:
    Exp* e;
    ReturnStm(){};
    ~ReturnStm(){};
    int accept(Visitor* visitor);
};

class FcallExp: public Exp {
public:
    string nombre;
    vector<Exp*> argumentos;
    int accept(Visitor* visitor);
    FcallExp(){};
    ~FcallExp(){};
};




class FunDec{
public:
    string nombre;
    TypeNode* returnType;  // Return type (nullptr for void)
    Body* cuerpo;
    vector<VarDec*> params;  // Parameters as VarDec nodes
    // Legacy support
    vector<string> Ptipos;   // Legacy: parameter types
    vector<string> Pnombres; // Legacy: parameter names
    int accept(Visitor* visitor);
    FunDec();
    ~FunDec();
};

// Type alias declaration
class TypeAliasDec {
public:
    string aliasName;
    TypeNode* underlying;
    TypeAliasDec(const string& a, TypeNode* u);
    int accept(Visitor* visitor);
    ~TypeAliasDec();
};

class Program{
public:
    list<TypeAliasDec*> typeAliases;  // Type alias declarations
    list<VarDec*> globalVars;         // Global variable declarations
    list<FunDec*> functions;          // Function declarations
    // Legacy support
    list<VarDec*> vdlist;             // Legacy var decls
    list<FunDec*> fdlist;             // Legacy func decls
    Program();
    ~Program();
    int accept(Visitor* visitor);
};



#endif // AST_H
