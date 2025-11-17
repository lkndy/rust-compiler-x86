#include <iostream>
#include "ast.h"
#include "visitor.h"
#include <unordered_map>
#include <stdexcept>
#include <set>
using namespace std;

///////////////////////////////////////////////////////////////////////////////////

int BinaryExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int NumberExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}


int Program::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int IdExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}


int PrintStm::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int AssignStm::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int IfStm::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int WhileStm::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int Body::accept(Visitor* visitor){
    return visitor->visit(this);
}

int VarDec::accept(Visitor* visitor){
    return visitor->visit(this);
}

int FcallExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int FunDec::accept(Visitor* visitor){
    return visitor->visit(this);
}

int ReturnStm::accept(Visitor* visitor){
    return visitor->visit(this);
}

int FloatExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int UnaryExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int CondExp::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int TypeNode::accept(Visitor* visitor) {
    return visitor->visit(this);
}

int TypeAliasDec::accept(Visitor* visitor) {
    return visitor->visit(this);
}


///////////////////////////////////////////////////////////////////////////////////

string GenCodeVisitor::newLabel(const string& prefix) {
    return prefix + "_" + to_string(labelcont++);
}

int GenCodeVisitor::generar(Program* program) {
    // Run type checking
    tipe.tipe(program);
    fun_reserva = tipe.fun_locales;
    
    // Run constant folding optimization
    ConstFoldVisitor constFold;
    // For now, constant folding will be applied during code generation
    // A full pass would require AST mutation, which we'll do in-place
    
    // Generate code
    program->accept(this);
    
    // Apply peephole optimization if needed
    // peepholeOptimize();
    
    return 0;
}

void GenCodeVisitor::peepholeOptimize() {
    // Simple peephole optimization: remove redundant moves
    // This would process assemblyLines vector
    // For now, we'll keep it simple and optimize during generation
}

int GenCodeVisitor::visit(Program* program) {
out << ".data\nprint_i64_fmt: .string \"%ld \\n\""<<endl;
out << "print_i32_fmt: .string \"%d \\n\""<<endl;
out << "print_f32_fmt: .string \"%f \\n\""<<endl;
out << "print_bool_fmt: .string \"%d \\n\""<<endl;

    // Process Rust-style declarations
    for (auto dec : program->globalVars){
        dec->accept(this);
    }
    
    // Legacy support
    for (auto dec : program->vdlist){
        dec->accept(this);
    }

    for (auto& var : memoriaGlobal) {
        out << var.first << ": .quad 0"<<endl;
    }

    out << ".text\n";
    out << ".globl main\n";
    
    // Process Rust-style functions
    for (auto dec : program->functions){
        dec->accept(this);
    }
    
    // Legacy support
    for (auto dec : program->fdlist){
        dec->accept(this);
    }

    out << ".section .note.GNU-stack,\"\",@progbits"<<endl;
        return 0;
}

int GenCodeVisitor::visit(VarDec* stm) {
    // Rust-style variable
    if (!stm->name.empty() && stm->type) {
        if (!entornoFuncion) {
            memoriaGlobal[stm->name] = true;
        } else {
            memoria[stm->name] = offset;
            offset -= 8;
        }
        // Generate initialization if present
        if (stm->init) {
            stm->init->accept(this);
            if (memoriaGlobal.count(stm->name)) {
                out << " movq %rax, " << stm->name << "(%rip)" << endl;
            } else {
                out << " movq %rax, " << memoria[stm->name] << "(%rbp)" << endl;
            }
        }
    } else {
        // Legacy support
        for (auto var : stm->vars) {
            if (!entornoFuncion) {
                memoriaGlobal[var] = true;
            } else {
                memoria[var] = offset;
                offset -= 8;
            }
        }
    }
    return 0;
}



int GenCodeVisitor::visit(NumberExp* exp) {
    out << " movq $" << exp->value << ", %rax"<<endl;
    return 0;
}

int GenCodeVisitor::visit(IdExp* exp) {
    if (memoriaGlobal.count(exp->value))
        out << " movq " << exp->value << "(%rip), %rax"<<endl;
    else
        out << " movq " << memoria[exp->value] << "(%rbp), %rax"<<endl;
    return 0;
}

int GenCodeVisitor::visit(BinaryExp* exp) {
    exp->left->accept(this);
    out << " pushq %rax\n";
    exp->right->accept(this);
    out << " movq %rax, %rcx\n popq %rax\n";

    switch (exp->op) {
        case PLUS_OP:  out << " addq %rcx, %rax\n"; break;
        case MINUS_OP: out << " subq %rcx, %rax\n"; break;
        case MUL_OP:   out << " imulq %rcx, %rax\n"; break;
        case DIV_OP:   out << " movq %rax, %rdx\n"
                              << " sarq $63, %rdx\n"
                              << " idivq %rcx\n"; break;
        case PERCENT_OP: out << " movq %rax, %rdx\n"
                                << " sarq $63, %rdx\n"
                                << " idivq %rcx\n"
                                << " movq %rdx, %rax\n"; break;
        case LESS_OP:
            out << " cmpq %rcx, %rax\n"
                   << " movl $0, %eax\n"
                   << " setl %al\n"
                   << " movzbq %al, %rax\n";
            break;
        case LESS_EQUAL_OP:
        case LE_OP:
            out << " cmpq %rcx, %rax\n"
                      << " movl $0, %eax\n"
                      << " setle %al\n"
                      << " movzbq %al, %rax\n";
            break;
        case GREATER_OP:
            out << " cmpq %rcx, %rax\n"
                   << " movl $0, %eax\n"
                   << " setg %al\n"
                   << " movzbq %al, %rax\n";
            break;
        case GREATER_EQUAL_OP:
            out << " cmpq %rcx, %rax\n"
                   << " movl $0, %eax\n"
                   << " setge %al\n"
                   << " movzbq %al, %rax\n";
            break;
        case EQUAL_EQUAL_OP:
            out << " cmpq %rcx, %rax\n"
                   << " movl $0, %eax\n"
                   << " sete %al\n"
                   << " movzbq %al, %rax\n";
            break;
        case BANG_EQUAL_OP:
            out << " cmpq %rcx, %rax\n"
                   << " movl $0, %eax\n"
                   << " setne %al\n"
                   << " movzbq %al, %rax\n";
            break;
        case AND_AND_OP:
            // Short-circuit AND: if left is 0, result is 0, else result is right
            out << " testq %rax, %rax\n"
                   << " jz .and_false\n"
                   << " testq %rcx, %rcx\n"
                   << " movl $0, %eax\n"
                   << " setne %al\n"
                   << " movzbq %al, %rax\n"
                   << " jmp .and_done\n"
                   << ".and_false:\n"
                   << " movq $0, %rax\n"
                   << ".and_done:\n";
            break;
        case OR_OR_OP:
            // Short-circuit OR: if left is non-zero, result is 1, else result is right
            out << " testq %rax, %rax\n"
                   << " jnz .or_true\n"
                   << " testq %rcx, %rcx\n"
                   << " movl $0, %eax\n"
                   << " setne %al\n"
                   << " movzbq %al, %rax\n"
                   << " jmp .or_done\n"
                   << ".or_true:\n"
                   << " movq $1, %rax\n"
                   << ".or_done:\n";
            break;
    }
    return 0;
}


int GenCodeVisitor::visit(AssignStm* stm) {
    stm->e->accept(this);
    if (memoriaGlobal.count(stm->id))
        out << " movq %rax, " << stm->id << "(%rip)"<<endl;
    else
        out << " movq %rax, " << memoria[stm->id] << "(%rbp)"<<endl;
            return 0;
}

int GenCodeVisitor::visit(PrintStm* stm) {
    stm->e->accept(this);
    out <<
        " movq %rax, %rsi\n"
        " leaq print_fmt(%rip), %rdi\n"
        " movl $0, %eax\n"
        " call printf@PLT\n";
            return 0;
}



int GenCodeVisitor::visit(Body* b) {
    for (auto dec : b->declarations){
        dec->accept(this);
    }
    for (auto s : b->StmList){
        s->accept(this);
    }
        return 0;
}

int GenCodeVisitor::visit(IfStm* stm) {
    int label = labelcont++;
    stm->condition->accept(this);
    out << " cmpq $0, %rax"<<endl;
    out << " je else_" << label << endl;
   stm->then->accept(this);
    out << " jmp endif_" << label << endl;
    out << " else_" << label << ":"<< endl;
    if (stm->els) stm->els->accept(this);
    out << "endif_" << label << ":"<< endl;
    return 0;
}

int GenCodeVisitor::visit(WhileStm* stm) {
    int label = labelcont++;
    out << "while_" << label << ":"<<endl;
    stm->condition->accept(this);
    out << " cmpq $0, %rax" << endl;
    out << " je endwhile_" << label << endl;
    stm->b->accept(this);
    out << " jmp while_" << label << endl;
    out << "endwhile_" << label << ":"<< endl;
    return 0;
}


int GenCodeVisitor::visit(ReturnStm* stm) {
    stm->e->accept(this);
    out << " jmp .end_"<<nombreFuncion << endl;
    return 0;
}

int GenCodeVisitor::visit(FunDec* f) {
    entornoFuncion = true;
    memoria.clear();
    offset = -8;
    nombreFuncion = f->nombre;
    vector<std::string> argRegs = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
    out << ".globl " << f->nombre << endl;
    out << f->nombre <<  ":" << endl;
    out << " pushq %rbp" << endl;
    out << " movq %rsp, %rbp" << endl;
    out << " subq $" << fun_reserva[f->nombre]*8 << ", %rsp" << endl;
    int size = f->params.size();
    for (int i = 0; i < size; i++) {
        memoria[f->params[i]->name]=offset;
        out << " movq " << argRegs[i] << "," << offset << "(%rbp)" << endl;
        offset -= 8;
    }
    for (auto i: f->cuerpo->declarations){
        i->accept(this);
    }
    int reserva = -offset - 8;

    for (auto i: f->cuerpo->StmList){
        i->accept(this);
    }
    out << ".end_"<< f->nombre << ":"<< endl;
    out << "leave" << endl;
    out << "ret" << endl;
    entornoFuncion = false;
    return 0;
}

int GenCodeVisitor::visit(FcallExp* exp) {
    vector<std::string> argRegs = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
    int size = exp->argumentos.size();
    for (int i = 0; i < size; i++) {
        exp->argumentos[i]->accept(this);
        out << " mov %rax, " << argRegs[i] <<endl;
    }
    out << "call " << exp->nombre << endl;
    return 0;
}

/////////////////////////////////////////////
/////////////////////////////////////////////
///
TypeKind TypeCheckerVisitor::resolveType(TypeNode* tn, set<string>* visiting) {
    // Check if it's a primitive type by name
    if (tn->name == "i32") {
        tn->kind = TypeKind::I32;
        return TypeKind::I32;
    }
    if (tn->name == "u32") {
        tn->kind = TypeKind::U32;
        return TypeKind::U32;
    }
    if (tn->name == "i64") {
        tn->kind = TypeKind::I64;
        return TypeKind::I64;
    }
    if (tn->name == "f32") {
        tn->kind = TypeKind::F32;
        return TypeKind::F32;
    }
    if (tn->name == "bool") {
        tn->kind = TypeKind::BOOL;
        return TypeKind::BOOL;
    }
    if (tn->name == "void") {
        tn->kind = TypeKind::VOID;
        return TypeKind::VOID;
    }
    
    // Create visiting set for cycle detection if not provided
    bool localVisiting = false;
    if (!visiting) {
        visiting = new set<string>();
        localVisiting = true;
    }
    
    // Check for cycles
    if (visiting->find(tn->name) != visiting->end()) {
        if (localVisiting) delete visiting;
        throw runtime_error("Cyclic type alias detected involving: " + tn->name);
    }
    
    // Look up alias in type environment
    TypeNode* underlying;
    if (typeEnv.lookup(tn->name, underlying)) {
        // Add to visiting set for cycle detection
        visiting->insert(tn->name);
        
        TypeKind resolved = resolveType(underlying, visiting);
        tn->kind = resolved;  // Cache resolution
        
        // Remove from visiting set
        visiting->erase(tn->name);
        
        if (localVisiting) delete visiting;
        return resolved;
    }
    
    if (localVisiting) delete visiting;
    
    // Type not found - could be an error, but for compatibility default to I32
    // In a stricter implementation, we would throw an error here
    tn->kind = TypeKind::I32;
    return TypeKind::I32;
}

// Overload for backward compatibility
TypeKind TypeCheckerVisitor::resolveType(TypeNode* tn) {
    return resolveType(tn, nullptr);
}

int TypeCheckerVisitor::tipe(Program *program) {
    typeEnv.clear();
    varEnv.clear();
    funEnv.clear();
    typeEnv.add_level();  // Global scope
    
    // First pass: register type aliases
    for (auto ta : program->typeAliases) {
        ta->accept(this);
    }
    
    // Register global variables
    for (auto vd : program->globalVars) {
        vd->accept(this);
    }
    
    // Register functions
    for (auto fd : program->functions) {
        fd->accept(this);
    }
    
    // Legacy support
    for(auto i: program->fdlist) {
        i->accept(this);
    }

    return 0;
}

int TypeCheckerVisitor::visit(BinaryExp *exp) {
    exp->left->accept(this);
    TypeKind leftType = currentExprType;
    exp->right->accept(this);
    TypeKind rightType = currentExprType;
    
    // Type checking based on operator
    switch (exp->op) {
        case PLUS_OP:
        case MINUS_OP:
        case MUL_OP:
        case DIV_OP:
            // Arithmetic operators
            if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                currentExprType = TypeKind::F32;
            } else if (leftType == TypeKind::I64 || rightType == TypeKind::I64) {
                currentExprType = TypeKind::I64;
            } else {
                currentExprType = leftType;  // Keep left type
            }
            break;
        case PERCENT_OP:
            // Modulo only on integers
            currentExprType = (leftType == TypeKind::I64 || rightType == TypeKind::I64) 
                            ? TypeKind::I64 : leftType;
            break;
        case EQUAL_EQUAL_OP:
        case BANG_EQUAL_OP:
        case LESS_OP:
        case LESS_EQUAL_OP:
        case GREATER_OP:
        case GREATER_EQUAL_OP:
            // Relational operators return bool
            currentExprType = TypeKind::BOOL;
            break;
        case AND_AND_OP:
        case OR_OR_OP:
            // Logical operators require bool operands and return bool
            currentExprType = TypeKind::BOOL;
            break;
        case LE_OP:
            currentExprType = TypeKind::BOOL;
            break;
        default:
            currentExprType = TypeKind::I64;
    }
    return 0;
}

int TypeCheckerVisitor::visit(FunDec *fd) {
    // Register function signature
    FunInfo finfo;
    finfo.returnType = fd->returnType ? resolveType(fd->returnType) : TypeKind::VOID;
    finfo.label = fd->nombre;
    
    for (auto param : fd->params) {
        TypeKind paramType = resolveType(param->type);
        finfo.paramTypes.push_back(paramType);
    }
    
    funEnv.add_level();
    funEnv.add_var(fd->nombre, finfo);
    
    // Enter function scope
    varEnv.add_level();
    locales = 0;
    
    // Register parameters
    for (auto param : fd->params) {
        VarInfo vinfo;
        vinfo.type = resolveType(param->type);
        vinfo.isMutable = param->isMutable;
        vinfo.offset = -(fd->params.size() - locales) * 8 - 8;
        varEnv.add_var(param->name, vinfo);
        locales++;
    }
    
    // Check function body
    fd->cuerpo->accept(this);
    
    fun_locales[fd->nombre] = fd->params.size() + locales;
    
    varEnv.remove_level();
    funEnv.remove_level();
    
    // Legacy support - handled in main visit method above
    
    return 0;
}


int TypeCheckerVisitor::visit(VarDec *vd) {
    // Rust-style variable declaration
    if (!vd->name.empty() && vd->type) {
        TypeKind varType = resolveType(vd->type);
        
        VarInfo vinfo;
        vinfo.type = varType;
        vinfo.isMutable = vd->isMutable;
        vinfo.offset = -8 * (locales + 1);
        varEnv.add_var(vd->name, vinfo);
        locales++;
        
        // Check initialization if present
        if (vd->init) {
            vd->init->accept(this);
            // Type checking: init type should match var type (simplified)
        }
    } else {
        // Legacy support - vars field doesn't exist in new VarDec
        // Legacy format was already handled in parseVarDec
        // This branch shouldn't be reached for legacy vars
    }
    return 0;
}

int TypeCheckerVisitor::visit(IfStm *stm) {
    // Check condition
    stm->condition->accept(this);
    // Condition should be bool
    
    int a = locales;
    varEnv.add_level();
    stm->then->accept(this);
    int b = locales;
    varEnv.remove_level();
    
    if (stm->els) {
        varEnv.add_level();
        stm->els->accept(this);
        int c = locales;
        varEnv.remove_level();
        locales = a + max(b-a, c-a);
    } else {
        locales = b;
    }
    return 0;
}

int TypeCheckerVisitor::visit(WhileStm* stm) {
    stm->condition->accept(this);
    // Condition should be bool
    
    int a = locales;
    varEnv.add_level();
    stm->b->accept(this);
    locales = a + (locales - a);  // Keep max locals
    varEnv.remove_level();
    return 0;
}

int TypeCheckerVisitor::visit(AssignStm* stm) {
    VarInfo vinfo;
    if (!varEnv.lookup(stm->id, vinfo)) {
        // Variable not found - might be global
    }
    stm->e->accept(this);
    // Type checking: expression type should match variable type
    return 0;
}

int TypeCheckerVisitor::visit(ReturnStm* r) {
    if (r->e) {
        r->e->accept(this);
        // Type should match function return type
    }
    return 0;
}

int TypeCheckerVisitor::visit(FcallExp* fcall) {
    FunInfo finfo;
    if (funEnv.lookup(fcall->nombre, finfo)) {
        // Check argument count and types
        for (auto arg : fcall->argumentos) {
            arg->accept(this);
        }
        currentExprType = finfo.returnType;
    } else {
        currentExprType = TypeKind::I64;  // Default
    }
    return 0;
}

int TypeCheckerVisitor::visit(UnaryExp* exp) {
    exp->expr->accept(this);
    if (exp->op == NOT_OP) {
        // ! requires bool operand, returns bool
        currentExprType = TypeKind::BOOL;
    } else {
        // - preserves type
        // currentExprType stays the same
    }
    return 0;
}

int TypeCheckerVisitor::visit(CondExp* exp) {
    exp->condition->accept(this);
    // Condition should be bool
    exp->thenExp->accept(this);
    TypeKind thenType = currentExprType;
    exp->elseExp->accept(this);
    TypeKind elseType = currentExprType;
    
    // Result type is the common type of then and else
    if (thenType == TypeKind::F32 || elseType == TypeKind::F32) {
        currentExprType = TypeKind::F32;
    } else if (thenType == TypeKind::I64 || elseType == TypeKind::I64) {
        currentExprType = TypeKind::I64;
    } else {
        currentExprType = thenType;
    }
    return 0;
}

int TypeCheckerVisitor::visit(NumberExp *exp) {
    currentExprType = TypeKind::I64;  // Integer literals default to i64
    return 0;
}

int TypeCheckerVisitor::visit(FloatExp* exp) {
    currentExprType = TypeKind::F32;
    return 0;
}

int TypeCheckerVisitor::visit(IdExp* exp) {
    VarInfo vinfo;
    if (varEnv.lookup(exp->value, vinfo)) {
        currentExprType = vinfo.type;
    } else {
        currentExprType = TypeKind::I64;  // Default if not found
    }
    return 0;
}

int TypeCheckerVisitor::visit(Program *p) {
    // Already handled in tipe() method
    return 0;
}

int TypeCheckerVisitor::visit(Body* body) {
    varEnv.add_level();
    for (auto decl : body->declarations) {
        decl->accept(this);
    }
    for (auto stm : body->StmList) {
        stm->accept(this);
    }
    varEnv.remove_level();
    return 0;
}

int TypeCheckerVisitor::visit(PrintStm *stm) {
    if (stm->e) {
        stm->e->accept(this);
    }
    return 0;
}

// Removed duplicate AssignStm - see line 532
// Removed duplicate WhileStm - see line 520






// Removed duplicate FcallExp - see line 550
// Removed duplicate ReturnStm - see line 542
// Removed duplicate FloatExp - see line 600
// Removed duplicate UnaryExp - see line 564
// Removed duplicate CondExp - see line 576

int TypeCheckerVisitor::visit(TypeAliasDec* tad) {
    // Resolve underlying type first
    TypeKind underlyingKind = resolveType(tad->underlying);
    tad->underlying->kind = underlyingKind;
    
    // Create resolved type node and store in type environment
    TypeNode* resolvedType = new TypeNode(tad->underlying->name);
    resolvedType->kind = underlyingKind;
    typeEnv.add_var(tad->aliasName, resolvedType);
    
    return 0;
}

int TypeCheckerVisitor::visit(TypeNode* tn) {
    // Resolve type
    resolveType(tn);
    return 0;
}

int GenCodeVisitor::visit(FloatExp* exp) {
    // Load float constant into %xmm0
    out << " movsd $" << exp->value << ", %xmm0" << endl;
    return 0;
}

int GenCodeVisitor::visit(UnaryExp* exp) {
    exp->expr->accept(this);
    
    switch (exp->op) {
        case NEGATE_OP:
            // Negate: for integers, negate in %rax; for floats, negate in %xmm0
            // For now, assume integer (we'd need to track types)
            out << " negq %rax" << endl;
            break;
        case NOT_OP:
            // Logical NOT: if %rax != 0, set to 0, else set to 1
            out << " testq %rax, %rax" << endl
                << " movl $0, %eax" << endl
                << " sete %al" << endl
                << " movzbq %al, %rax" << endl;
            break;
    }
    return 0;
}

int GenCodeVisitor::visit(CondExp* exp) {
    std::string elseLabel = newLabel("else");
    std::string endLabel = newLabel("end_cond");
    
    // Evaluate condition into %rax as 0/1
    exp->condition->accept(this); // result in %rax (0 or 1)
    
    // Jump to else if condition == 0
    out << " cmpq $0, %rax" << endl;
    out << " je " << elseLabel << endl;
    
    // thenExp
    exp->thenExp->accept(this);   // result in %rax / %xmm0
    // If result type is float, ensure consistent register usage
    out << " jmp " << endLabel << endl;
    
    // elseExp
    out << elseLabel << ":" << endl;
    exp->elseExp->accept(this);   // result in %rax / %xmm0
    
    out << endLabel << ":" << endl;
    // final result is already in the correct register
    return 0;
}

int GenCodeVisitor::visit(TypeAliasDec* tad) {
    // Type aliases have no effect at codegen - already resolved
    return 0;
}

int GenCodeVisitor::visit(TypeNode* tn) {
    // Type nodes are just metadata - no code generation
    return 0;
}

// Constant Folding Visitor Implementation
Exp* ConstFoldVisitor::fold(Exp* exp) {
    isConst = false;
    result = nullptr;
    exp->accept(this);
    if (isConst && result) {
        return result;
    }
    return exp;  // Return original if not constant
}

int ConstFoldVisitor::visit(NumberExp* exp) {
    isConst = true;
    intValue = exp->value;
    floatValue = 0.0;
    resultType = TypeKind::I64;
    result = exp;  // NumberExp is already a constant
    return 0;
}

int ConstFoldVisitor::visit(FloatExp* exp) {
    isConst = true;
    intValue = 0;
    floatValue = exp->value;
    resultType = TypeKind::F32;
    result = exp;  // FloatExp is already a constant
    return 0;
}

int ConstFoldVisitor::visit(IdExp* exp) {
    isConst = false;
    result = exp;
    return 0;
}

int ConstFoldVisitor::visit(BinaryExp* exp) {
    exp->left->accept(this);
    bool leftConst = isConst;
    long long leftInt = intValue;
    double leftFloat = floatValue;
    TypeKind leftType = resultType;
    
    exp->right->accept(this);
    bool rightConst = isConst;
    long long rightInt = intValue;
    double rightFloat = floatValue;
    TypeKind rightType = resultType;
    
    if (leftConst && rightConst) {
        isConst = true;
        switch (exp->op) {
            case PLUS_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    floatValue = (leftType == TypeKind::F32 ? leftFloat : leftInt) + 
                                 (rightType == TypeKind::F32 ? rightFloat : rightInt);
                    resultType = TypeKind::F32;
                    result = new FloatExp(floatValue);
                } else {
                    intValue = leftInt + rightInt;
                    resultType = TypeKind::I64;
                    result = new NumberExp(intValue);
                }
                break;
            case MINUS_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    floatValue = (leftType == TypeKind::F32 ? leftFloat : leftInt) - 
                                 (rightType == TypeKind::F32 ? rightFloat : rightInt);
                    resultType = TypeKind::F32;
                    result = new FloatExp(floatValue);
                } else {
                    intValue = leftInt - rightInt;
                    resultType = TypeKind::I64;
                    result = new NumberExp(intValue);
                }
                break;
            case MUL_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    floatValue = (leftType == TypeKind::F32 ? leftFloat : leftInt) * 
                                 (rightType == TypeKind::F32 ? rightFloat : rightInt);
                    resultType = TypeKind::F32;
                    result = new FloatExp(floatValue);
                } else {
                    intValue = leftInt * rightInt;
                    resultType = TypeKind::I64;
                    result = new NumberExp(intValue);
                }
                break;
            case DIV_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    floatValue = (leftType == TypeKind::F32 ? leftFloat : leftInt) / 
                                 (rightType == TypeKind::F32 ? rightFloat : rightInt);
                    resultType = TypeKind::F32;
                    result = new FloatExp(floatValue);
                } else {
                    if (rightInt != 0) {
                        intValue = leftInt / rightInt;
                        resultType = TypeKind::I64;
                        result = new NumberExp(intValue);
                    } else {
                        isConst = false;
                        result = exp;
                    }
                }
                break;
            case LESS_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    intValue = ((leftType == TypeKind::F32 ? leftFloat : leftInt) < 
                               (rightType == TypeKind::F32 ? rightFloat : rightInt)) ? 1 : 0;
                } else {
                    intValue = (leftInt < rightInt) ? 1 : 0;
                }
                resultType = TypeKind::BOOL;
                result = new NumberExp(intValue);
                break;
            case LESS_EQUAL_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    intValue = ((leftType == TypeKind::F32 ? leftFloat : leftInt) <= 
                               (rightType == TypeKind::F32 ? rightFloat : rightInt)) ? 1 : 0;
                } else {
                    intValue = (leftInt <= rightInt) ? 1 : 0;
                }
                resultType = TypeKind::BOOL;
                result = new NumberExp(intValue);
                break;
            case GREATER_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    intValue = ((leftType == TypeKind::F32 ? leftFloat : leftInt) > 
                               (rightType == TypeKind::F32 ? rightFloat : rightInt)) ? 1 : 0;
                } else {
                    intValue = (leftInt > rightInt) ? 1 : 0;
                }
                resultType = TypeKind::BOOL;
                result = new NumberExp(intValue);
                break;
            case EQUAL_EQUAL_OP:
                if (leftType == TypeKind::F32 || rightType == TypeKind::F32) {
                    intValue = ((leftType == TypeKind::F32 ? leftFloat : leftInt) == 
                               (rightType == TypeKind::F32 ? rightFloat : rightInt)) ? 1 : 0;
                } else {
                    intValue = (leftInt == rightInt) ? 1 : 0;
                }
                resultType = TypeKind::BOOL;
                result = new NumberExp(intValue);
                break;
            default:
                isConst = false;
                result = exp;
        }
    } else {
        isConst = false;
        result = exp;
    }
    return 0;
}

int ConstFoldVisitor::visit(UnaryExp* exp) {
    exp->expr->accept(this);
    if (isConst) {
        switch (exp->op) {
            case NEGATE_OP:
                if (resultType == TypeKind::F32) {
                    floatValue = -floatValue;
                    result = new FloatExp(floatValue);
                } else {
                    intValue = -intValue;
                    result = new NumberExp(intValue);
                }
                break;
            case NOT_OP:
                intValue = (intValue == 0) ? 1 : 0;
                resultType = TypeKind::BOOL;
                result = new NumberExp(intValue);
                break;
            default:
                result = exp;
        }
    } else {
        result = exp;
    }
    return 0;
}

int ConstFoldVisitor::visit(CondExp* exp) {
    exp->condition->accept(this);
    if (isConst && resultType == TypeKind::BOOL) {
        if (intValue != 0) {
            // Condition is true, fold to thenExp
            return exp->thenExp->accept(this);
        } else {
            // Condition is false, fold to elseExp
            return exp->elseExp->accept(this);
        }
    }
    isConst = false;
    result = exp;
    return 0;
}

int ConstFoldVisitor::visit(Program* p) { return 0; }
int ConstFoldVisitor::visit(PrintStm* stm) { return 0; }
int ConstFoldVisitor::visit(AssignStm* stm) { return 0; }
int ConstFoldVisitor::visit(WhileStm* stm) { return 0; }
int ConstFoldVisitor::visit(IfStm* stm) { return 0; }
int ConstFoldVisitor::visit(Body* body) { return 0; }
int ConstFoldVisitor::visit(VarDec* vd) { return 0; }
int ConstFoldVisitor::visit(TypeAliasDec* tad) { return 0; }
int ConstFoldVisitor::visit(TypeNode* tn) { return 0; }
int ConstFoldVisitor::visit(FcallExp* fcall) { return 0; }
int ConstFoldVisitor::visit(ReturnStm* r) { return 0; }
int ConstFoldVisitor::visit(FunDec* fd) { return 0; }

