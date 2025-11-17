#ifndef VISITOR_H
#define VISITOR_H
#include "ast.h"
#include "environment.h"
#include <list>
#include <vector>
#include <unordered_map>
#include <string>
#include <ostream>
#include <set>
using namespace std;

class BinaryExp;
class NumberExp;
class FloatExp;
class UnaryExp;
class CondExp;
class TypeNode;
class Program;
class PrintStm;
class WhileStm;
class IfStm;
class AssignStm;
class Body;
class VarDec;
class TypeAliasDec;
class FcallExp;
class ReturnStm;
class FunDec;


class Visitor {
public:
    virtual int visit(BinaryExp* exp) = 0;
    virtual int visit(NumberExp* exp) = 0;
    virtual int visit(FloatExp* exp) = 0;
    virtual int visit(UnaryExp* exp) = 0;
    virtual int visit(CondExp* exp) = 0;
    virtual int visit(IdExp* exp) = 0;
    virtual int visit(Program* p) = 0;
    virtual int visit(PrintStm* stm) = 0;
    virtual int visit(WhileStm* stm) = 0;
    virtual int visit(IfStm* stm) = 0;
    virtual int visit(AssignStm* stm) = 0;
    virtual int visit(Body* body) = 0;
    virtual int visit(VarDec* vd) = 0;
    virtual int visit(TypeAliasDec* tad) = 0;
    virtual int visit(TypeNode* tn) = 0;
    virtual int visit(FcallExp* fcall) = 0;
    virtual int visit(ReturnStm* r) = 0;
    virtual int visit(FunDec* fd) = 0;
    virtual ~Visitor() = default;
};


// Type information structures
struct VarInfo {
    TypeKind type;
    int offset;
    bool isMutable;
};

struct FunInfo {
    TypeKind returnType;
    vector<TypeKind> paramTypes;
    string label;
};

class TypeCheckerVisitor : public Visitor {
private:
    Environment<TypeNode*> typeEnv;      // Type alias resolution
    Environment<VarInfo> varEnv;         // Variable environment
    Environment<FunInfo> funEnv;         // Function environment
    TypeKind resolveType(TypeNode* tn, std::set<std::string>* visiting = nullptr);  // Resolve type alias to primitive (with cycle detection)
    TypeKind currentExprType;            // Type of current expression being checked
    
public:
    unordered_map<string,int> fun_locales;
    int locales;
    int tipe(Program* program);
    int visit(BinaryExp* exp) override;
    int visit(NumberExp* exp) override;
    int visit(FloatExp* exp) override;
    int visit(UnaryExp* exp) override;
    int visit(CondExp* exp) override;
    int visit(IdExp* exp) override;
    int visit(Program* p) override ;
    int visit(PrintStm* stm) override;
    int visit(AssignStm* stm) override;
    int visit(WhileStm* stm) override;
    int visit(IfStm* stm) override;
    int visit(Body* body) override;
    int visit(VarDec* vd) override;
    int visit(TypeAliasDec* tad) override;
    int visit(TypeNode* tn) override;
    int visit(FcallExp* fcall) override;
    int visit(ReturnStm* r) override;
    int visit(FunDec* fd) override;
};


// Constant Folding Visitor
class ConstFoldVisitor : public Visitor {
private:
    Exp* result;
    bool isConst;
    long long intValue;
    double floatValue;
    TypeKind resultType;
    
public:
    ConstFoldVisitor() : result(nullptr), isConst(false), intValue(0), floatValue(0.0), resultType(TypeKind::I64) {}
    Exp* fold(Exp* exp);  // Fold expression and return constant if possible
    Exp* getResult() { return result; }
    int visit(BinaryExp* exp) override;
    int visit(NumberExp* exp) override;
    int visit(FloatExp* exp) override;
    int visit(UnaryExp* exp) override;
    int visit(CondExp* exp) override;
    int visit(IdExp* exp) override;
    int visit(Program* p) override;
    int visit(PrintStm* stm) override;
    int visit(AssignStm* stm) override;
    int visit(WhileStm* stm) override;
    int visit(IfStm* stm) override;
    int visit(Body* body) override;
    int visit(VarDec* vd) override;
    int visit(TypeAliasDec* tad) override;
    int visit(TypeNode* tn) override;
    int visit(FcallExp* fcall) override;
    int visit(ReturnStm* r) override;
    int visit(FunDec* fd) override;
};

class GenCodeVisitor : public Visitor {
private:
    std::ostream& out;
    vector<string> assemblyLines;  // Store assembly for peephole optimization
    
public:
    TypeCheckerVisitor tipe;
    unordered_map<string,int> fun_reserva;
    GenCodeVisitor(std::ostream& out) : out(out) {}
    int generar(Program* program);
    void peepholeOptimize();  // Peephole optimization on generated assembly
    unordered_map<string, int> memoria;
    unordered_map<string, bool> memoriaGlobal;
    int offset = -8;
    int labelcont = 0;
    bool entornoFuncion = false;
    string nombreFuncion;
    string newLabel(const string& prefix);
    int visit(BinaryExp* exp) override;
    int visit(NumberExp* exp) override;
    int visit(FloatExp* exp) override;
    int visit(UnaryExp* exp) override;
    int visit(CondExp* exp) override;
    int visit(IdExp* exp) override;
    int visit(Program* p) override ;
    int visit(PrintStm* stm) override;
    int visit(AssignStm* stm) override;
    int visit(WhileStm* stm) override;
    int visit(IfStm* stm) override;
    int visit(Body* body) override;
    int visit(VarDec* vd) override;
    int visit(TypeAliasDec* tad) override;
    int visit(TypeNode* tn) override;
    int visit(FcallExp* fcall) override;
    int visit(ReturnStm* r) override;
    int visit(FunDec* fd) override;
};



#endif // VISITOR_H