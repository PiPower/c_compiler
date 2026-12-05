#pragma once
#include "AstNode.hpp"
#include "../LangTypes.hpp"
#include <unordered_map>
#include "Preprocessor.hpp"
#include "CodeGen.hpp"
#include "Expression.hpp"
#include <tuple>
constexpr size_t  POINTER_SIZE = 8;

struct ParamDesc
{
    BuiltIn::Type lType;
    BuiltIn::Type rType;
    int64_t lIdx;
    int64_t rIdx;
};

struct CurrentFunction
{
    SymbolFunction* symFn;
    std::stack<int64_t> labels;
    std::stack<int64_t> contLabel;
    std::unordered_map<std::string_view, int64_t> namedLabels;
    int64_t retIdx;
    int64_t retVal;
    bool breakCalled; // informs switch statement whether break was called
};

struct ArgDesc
{
    Operator op;
    const SymbolFunction* symFn;
    BuiltIn::Type paramType;
    size_t parmIdx; 
};

struct ElemPtrInfo
{
    int64_t id;
    BuiltIn::Type type;
    uint32_t internalPtrCount;
    std::string_view typeName;
    const SymbolType* symType;
};

typedef std::tuple<std::vector<ParamDesc>, std::vector<bool>> ParamTuple;
struct SemanticAnalyzer
{
    SemanticAnalyzer(FileManager* manager, SymbolTable* symTab);
    void Analyze(const Ast::Node* root);
    void AnalyzeDeclaration(const Ast::Node* declSpecs, const Ast::Node* initDeclList);
    void AnalyzeFunctionDef(const Ast::Node* body, const Ast::Node* decl);
    void AnalyzeFunctionDecl(DeclSpecs* spec, Declarator* decl);
    Declarator ProcessDecl(const Ast::Node* declarator, std::stack<const Ast::Node*>* accessTypes, bool isAbstract, const AccessArray* typedefAcc);
    FunctionParams* ProcessFnParams(const Ast::Node* paramsNode, size_t* paramCount);
    StructDeclaration AnalyzeStructDeclaration(const Ast::Node* declSpecs, const Ast::Node* structDeclList);
    void AnalyzeTypedef(DeclSpecs* declSpec, const Ast::Node* initDeclList);
    void AnalyzeStructUnion(const Ast::Node* structTree, DeclSpecs* spec, bool isStruct);
    void AnalyzeInitDeclList(DeclSpecs* declSpec, const Ast::Node* initDeclList);
    Declarator AnalyzeDeclarator(const Ast::Node* declarator, const AccessArray* typedefAcc, const Ast::Node *initExpr);
    void AnalyzeEnum(const Ast::Node* enumTree, DeclSpecs* spec);
    void DeduceInferableArrSize(Declarator* decl);
    int BuiltInBitCount(BuiltIn::Type type);
    std::vector<bool> AnalyzeFunctionParams(const DeclSpecs *declSpec, const Declarator* fnDecl, int* usedIntReg, bool startFunctionBody);
    BuiltIn::Type BitCountToIntegerType(uint8_t BitCount, bool isSigned);
    void AnalyzeSimpleType(const Ast::Node* typeSequence, DeclSpecs* spec);
    bool NamesAType(const std::string_view& identifier);
    void AnalyzeVariableDecl(const DeclSpecs* spec, const Declarator* decl);
    void AnalyzeGlobalVarDecl(const DeclSpecs* spec, const Declarator* decl);
    void InitGlobalVar(const SymbolVariable* symVar);
    int64_t AnalyzeFnCallStart(const Ast::Node* callRoot, const SymbolFunction* symFn, const std::string_view& fnName);
    ParamTuple IterateOverParams(const FnDecl* paramDecl, int* usedInts);
    std::vector<BuiltIn::Type> IterateOverParamsForBuilints(const FnDecl* paramDecl, int* usedInts);
    std::vector<ArgDesc> AnalyzeFnCallArgs(const Ast::Node* callRoot, const SymbolFunction* symFn);
    void InitArray(
        const AccessArray* accArr, 
        const Ast::Node* initExpr, 
        const SymbolVariable* symVar, 
        std::vector<uint64_t>* parentPosition);

    void AnalyzeLocalVarDecl(
        const DeclSpecs* spec,
        const Declarator* decl, 
        bool needsEmission = true,
        int64_t preallocatedIdx = INDEX_INVALID);

    void StartFunction(SymbolFunction* symFn, bool declareFunc);
    void StopFunction(bool declareFunc);
    uint64_t GetAnnonymousStructId();
    uint64_t GetAnnonymousUnionId();
    bool IsMemberPointer(const Member* member);
    std::string_view SimpleTypeToString(BuiltIn::Type type);
    DeclSpecs AnalyzeDeclSpec(const Ast::Node* declSpecs);
    void InitLocalVariable(const SymbolVariable* symVar);
    ExprRet ResolveAssignment(ExprRet dst, ExprRet src);
    // expressions
    int64_t HandleNotEqZero(ExprRet res);
    void HandleTypePromotion(const ExprRet* left, const ExprRet* right, ExprRet* outLeft, ExprRet* outRight);
    void HandleStructInit(const ExprRet& structDesc, const Ast::Node* initializerList);
    void HandleStructAssignment(const ExprRet& dst, const ExprRet& src);
    ElemPtrInfo GetPtrInfoFromDesignator(    
        const StructDesc &structDesc,
        const std::string_view& typenameView,
        const Ast::Node* designator, 
        int64_t varIdx,
        int64_t prevMemberIdx,
        int64_t* memberIdx);
    ExprRet AnalyzeInitializer(bool isGlobal, const DeclSpecs *spec, const AccessArray *accArr, const Ast::Node *initializer, bool isComplexType);
    ExprRet AnalyzeExpr(const Ast::Node* root);
    ExprRet HandleUpdateOp(const Ast::Node* root, bool increment, bool post);
    ExprRet HandlePtrAccess(const Ast::Node* root);
    ExprRet CompoundLiteral(const Ast::Node* literal);
    ExprRet LoadCharacter(const Ast::Node* character);
    ExprRet LoadConstant(const Ast::Node* constant);
    ExprRet LoadStringLiteral(const Ast::Node* string);
    ExprRet HandleLogicalOps(const Ast::Node* root);
    ExprRet HandleInitExpr(const Ast::Node* root);
    ExprRet HandleSizeof(const Ast::Node* root);
    ExprRet HandleFunctionCall(const Ast::Node* root);
    ExprRet HandlePtrCall(const Ast::Node* root, const ExprRet& fnExpr);
    ExprRet HandleFunctionCall(const Ast::Node* root, SymbolFunction* symFn, const std::string_view& fnName);
    ExprRet HandleNegate(const Ast::Node* root);
    ExprRet HandleCondExpr(const Ast::Node* root);
    ExprRet HandleCast(const Ast::Node* root);
    ExprRet HandleStructAccess(const Ast::Node* root);
    ExprRet HandlePtrStructAccess(const Ast::Node* root);
    ExprRet HandleOpMinus(const Ast::Node* root);
    ExprRet HandleArrayAccess(const Ast::Node* root);
    ExprRet HandleAssignment(const Ast::Node* root);
    ExprRet HandleSimpleAssignment(const ExprRet* dst, const ExprRet* src);
    ExprRet HandlePointerAssignment(const ExprRet* dst, const ExprRet* src);
    ExprRet HandleGetAddr(const Ast::Node* root);
    ExprRet HandleIdentifier(const Ast::Node* root);
    ExprRet HandleIdentifier(const std::string_view& name);
    ExprRet HandleTypeConversion(const ExprRet* src, BuiltIn::Type newType);
    // statement
    void SwitchStatement(const Ast::Node* root);
    void IfBlock(const Ast::Node* root, int64_t exitLabel);
    void IfStatement(const Ast::Node* root);
    void RetStatement(const Ast::Node* root);
    void WhileStatement(const Ast::Node* root);
    void DoWhileStatement(const Ast::Node* root);
    void ForLoopStatement(const Ast::Node* root);
    void BreakStatement(const Ast::Node* root);
    void LabelStatement(const Ast::Node* root);
    void GotoStatement(const Ast::Node* root);
    // misc
    ElemPtrInfo LoadElemPtr(
        const StructDesc &structDesc,
        const std::string_view& element, 
        const std::string_view& typenameView, 
        int64_t varIdx);
    int TryEmitValueStruct(const StructDesc& str, bool isLast, int usedValueCount, ParamDesc* paramDesc);
    ExprRet LoadVariable(const ExprRet& ret);
    ExprRet LoadPtr(const ExprRet& ret);
    void WriteCodeToFile(const char* filename);
    void WriteCodeToFile(int fd);
    void HandleNotZeroComparison(const ExprRet& cond, int64_t bodyLabel, int64_t exitLabel);
    bool CompareParams(size_t paramCount, const FunctionParams* p1, const FunctionParams* p2);
    bool CompareDeclSpec(const DeclSpecs* s1, const DeclSpecs* s2);
    bool CompareDeclarators(const Declarator* d1, const Declarator* d2);
    void EmitUninitializedGlobals();
    void ResolveIntegralPromotion(const BuiltIn::Type& left, const BuiltIn::Type& right, BuiltIn::Type* outLeft, BuiltIn::Type* outRight);
    int GetIntRank(BuiltIn::Type type);
    void BinaryExprProlog(ExprRet* left, ExprRet* right, const Ast::Node* leftTerm, const Ast::Node* rightTerm);
    int64_t PointerArg(const FunctionParams& param, const ExprRet& result);
    void StructArg(
        const SymbolFunction& symFn,
        size_t argIdx, 
        const FunctionParams& param,
        const ExprRet& result, 
        const Ast::Node* callRoot,
        ArgDesc* left,
        ArgDesc* right,
        int usedIntRegs);
    Operator ValueArg(const FunctionParams& param, const ExprRet& result);
    ExprRet ConstructConstantExprRet(BuiltIn::Type type, const Typed::Number& num);

    SymbolTable* symTab;
    FileManager* manager;
    NodeExecutor ne;
    CodeGen codeGen;
    std::unordered_set<SymbolVariable*> uninitGlobals;
    std::unordered_set<SymbolFunction*> maybeUndefinedFuncs;
    CurrentFunction currFn;
    // used as local string to avoid constant re allocation
    // it is not guaranted to be valid after call to any SEMA function
    Logger logger;
    PagedHeap utilHeap;
};


