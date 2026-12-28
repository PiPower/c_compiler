#include "Module.hpp"
#include "LexerLlvm.hpp"
#include "Llvm.hpp"
#include <string.h>
#define IssueWarning(logger, tokenIr, errorMsg, ...) do { \
    logger.IssueWarningImpl(tokenIr.offset, tokenIr.line, errorMsg __VA_OPT__(,) __VA_ARGS__); \
    exit(-1); \
} while (false);

namespace llvm
{

struct ProcessingState
{
    Module* targetModule;
    LexerLlvm lexer;
    Logger log;
};


using ComponentLlvm = std::variant<std::monostate, Variable, FunctionGraph, Attributtes>;

inline static bool IsBinaryOperand(const TokenIr& token)
{
    return token.kind == IR::TokenKind::IntegerLiteral || 
           token.kind == IR::TokenKind::LocalVariable || 
           token.kind == IR::TokenKind::GlobalVariable;
}

inline static bool IsTokenKeyword(const TokenIr& token, IR::Keyword kwd)
{
    return token.kind == IR::TokenKind::Keyword &&
            std::holds_alternative<IR::Keyword>(token.spec) &&
            std::get<0>(token.spec) == kwd;
}

inline static bool IsTokenKeyword(const TokenIr& token)
{
    return token.kind == IR::TokenKind::Keyword &&
            std::holds_alternative<IR::Keyword>(token.spec);
}

static uint16_t getFastMathFlag(const TokenIr& token)
{
    if (!IsTokenKeyword(token))
        return 0;

    switch (std::get<IR::Keyword>(token.spec))
    {
    case IR::Keyword::Nnan: return 1u << 0;
    case IR::Keyword::Ninf: return 1u << 1;
    case IR::Keyword::Nsz: return 1u << 2;
    case IR::Keyword::Arcp: return 1u << 3;
    case IR::Keyword::Contract: return 1u << 4;
    case IR::Keyword::Reassoc: return 1u << 5;
    case IR::Keyword::Afn: return 1u << 6;
    case IR::Keyword::Fast: return 0x7f;
    default: return 0;
    }
}

static llvm::Linkage isLinkage(const TokenIr& token)
{
    if (!IsTokenKeyword(token))
        return llvm::Linkage::Unspecified;

    switch (std::get<IR::Keyword>(token.spec))
    {
        case IR::Keyword::Private: return llvm::Linkage::Private;
        case IR::Keyword::Internal: return llvm::Linkage::Internal;
        case IR::Keyword::AvailableExternally: return llvm::Linkage::AvailableExternally;
        case IR::Keyword::Linkonce: return llvm::Linkage::LinkOnce;
        case IR::Keyword::LinkonceOdr: return llvm::Linkage::LinkOnceODR;
        case IR::Keyword::Weak: return llvm::Linkage::Weak;
        case IR::Keyword::WeakOdr: return llvm::Linkage::WeakODR;
        case IR::Keyword::Appending: return llvm::Linkage::Appending;
        case IR::Keyword::Common: return llvm::Linkage::Common;
        case IR::Keyword::ExternWeak: return llvm::Linkage::ExternalWeak;
        case IR::Keyword::External: return llvm::Linkage::External;
        default: return llvm::Linkage::Unspecified;
    }
}

static llvm::PreemptionSpecifier isPreemptionSpecifier(const TokenIr& token)
{
    if (!IsTokenKeyword(token))
        return llvm::PreemptionSpecifier::Unspecified;

    switch (std::get<IR::Keyword>(token.spec))
    {
        case IR::Keyword::DsoLocal: return llvm::PreemptionSpecifier::DSOLocal;
        case IR::Keyword::DsoPreemptable: return llvm::PreemptionSpecifier::DSOPreemptable;
        default: return llvm::PreemptionSpecifier::Unspecified;
    }
}

static llvm::Visibility isVisibility(const TokenIr& token)
{
    if (!IsTokenKeyword(token))
        return llvm::Visibility::Unspecified;

    switch (std::get<IR::Keyword>(token.spec))
    {
        case IR::Keyword::Default: return llvm::Visibility::Default;
        case IR::Keyword::Hidden: return llvm::Visibility::Hidden;
        case IR::Keyword::Protected: return llvm::Visibility::Protected;
        default: return llvm::Visibility::Unspecified;
    }
}

static llvm::DLLStorageClass isDLLStorageClass(const TokenIr& token)
{
    if (!IsTokenKeyword(token))
        return llvm::DLLStorageClass::Unspecified;

    switch (std::get<IR::Keyword>(token.spec))
    {
        case IR::Keyword::DLLImport: return llvm::DLLStorageClass::DLLImport;
        case IR::Keyword::DLLExport: return llvm::DLLStorageClass::DLLExport;
        default: return llvm::DLLStorageClass::Unspecified;
    }
}

static llvm::CallingConvention isCallingConvention(const TokenIr& token)
{
    if (!IsTokenKeyword(token))
        return llvm::CallingConvention::Unspecified;

    switch (std::get<IR::Keyword>(token.spec))
    {
        case IR::Keyword::Ccc: return llvm::CallingConvention::C;
        case IR::Keyword::Fastcc: return llvm::CallingConvention::Fast;
        case IR::Keyword::Coldcc: return llvm::CallingConvention::Cold;
        case IR::Keyword::Ghccc: return llvm::CallingConvention::GHC;
        case IR::Keyword::AnyRegcc: return llvm::CallingConvention::AnyReg;
        case IR::Keyword::PreserveMostcc: return llvm::CallingConvention::PreserveMost;
        case IR::Keyword::PreserveAllcc: return llvm::CallingConvention::PreserveAll;
        case IR::Keyword::PreserveNonecc: return llvm::CallingConvention::PreserveNone;
        case IR::Keyword::CxxFastTlscc: return llvm::CallingConvention::CXXFastTLS;
        case IR::Keyword::Tailcc: return llvm::CallingConvention::Tail;
        case IR::Keyword::CfGuardCheckcc: return llvm::CallingConvention::CFGuardCheck;
        case IR::Keyword::Swiftcc: return llvm::CallingConvention::Swift;
        case IR::Keyword::SwiftTailcc: return llvm::CallingConvention::SwiftTail;
        case IR::Keyword::X86Stdcallcc: return llvm::CallingConvention::X86StdCall;
        case IR::Keyword::X86Fastcallcc: return llvm::CallingConvention::X86FastCall;
        case IR::Keyword::X86Thiscallcc: return llvm::CallingConvention::X86ThisCall;
        case IR::Keyword::X86Vectorcallcc: return llvm::CallingConvention::X86VectorCall;
        case IR::Keyword::X86Regcallcc: return llvm::CallingConvention::X86RegCall;
        case IR::Keyword::X86Intrcc: return llvm::CallingConvention::X86_INTR;
        case IR::Keyword::X86_64SysVcc: return llvm::CallingConvention::X86_64SysV;
        case IR::Keyword::Win64cc: return llvm::CallingConvention::Win64;
        case IR::Keyword::ArmApcscc: return llvm::CallingConvention::ARMAPCS;
        case IR::Keyword::ArmAapcscc: return llvm::CallingConvention::ARM_AAPCS;
        case IR::Keyword::ArmAapcsVfpcc: return llvm::CallingConvention::ARM_AAPCSVFP;
        case IR::Keyword::Aarch64VectorPcs: return llvm::CallingConvention::AArch64VectorCall;
        case IR::Keyword::Aarch64SveVectorPcs: return llvm::CallingConvention::AArch64SVEVectorCall;
        case IR::Keyword::Msp430Intrcc: return llvm::CallingConvention::MSP430INTR;
        case IR::Keyword::AvrIntrcc: return llvm::CallingConvention::AVRINTR;
        case IR::Keyword::AvrSignalcc: return llvm::CallingConvention::AVRSignal;
        case IR::Keyword::PtxKernel: return llvm::CallingConvention::PTXKernel;
        case IR::Keyword::PtxDevice: return llvm::CallingConvention::PTXDevice;
        case IR::Keyword::SpirFunc: return llvm::CallingConvention::SPIRFunc;
        case IR::Keyword::SpirKernel: return llvm::CallingConvention::SPIRKernel;
        case IR::Keyword::IntelOclBicc: return llvm::CallingConvention::IntelOCLBICC;
        case IR::Keyword::AmdgpuVs: return llvm::CallingConvention::AMDGPUVS;
        case IR::Keyword::AmdgpuGs: return llvm::CallingConvention::AMDGPUGS;
        case IR::Keyword::AmdgpuPs: return llvm::CallingConvention::AMDGPUPS;
        case IR::Keyword::AmdgpuCs: return llvm::CallingConvention::AMDGPUCS;
        case IR::Keyword::AmdgpuLs: return llvm::CallingConvention::AMDGPULS;
        case IR::Keyword::AmdgpuHs: return llvm::CallingConvention::AMDGPUHS;
        case IR::Keyword::AmdgpuEs: return llvm::CallingConvention::AMDGPUES;
        case IR::Keyword::AmdgpuKernel: return llvm::CallingConvention::AMDGPUKernel;
        case IR::Keyword::AmdgpuGfx: return llvm::CallingConvention::AMDGPUGfx;
        case IR::Keyword::M68kRtdcc: return llvm::CallingConvention::M68k_INTR;
        case IR::Keyword::RiscvVectorCc: return llvm::CallingConvention::RISCVVectorCall;
        default:
            return llvm::CallingConvention::Unspecified;
    }
}

static llvm::ReturnAttribute isReturnAttribute(const TokenIr& token)
{
    if (!IsTokenKeyword(token))
        return llvm::ReturnAttribute::Unspecified;

    switch (std::get<IR::Keyword>(token.spec))
    {
        case IR::Keyword::SignExt: return llvm::ReturnAttribute::SignExt;
        case IR::Keyword::ZeroExt: return llvm::ReturnAttribute::ZeroExt;
        case IR::Keyword::InReg: return llvm::ReturnAttribute::InReg;
        case IR::Keyword::NoAlias: return llvm::ReturnAttribute::NoAlias;
        case IR::Keyword::NonNull: return llvm::ReturnAttribute::NonNull;
        case IR::Keyword::NoUndef: return llvm::ReturnAttribute::NoUndef;
        case IR::Keyword::Dereferenceable: return llvm::ReturnAttribute::Dereferenceable;
        case IR::Keyword::DereferenceableOrNull: return llvm::ReturnAttribute::DereferenceableOrNull;
        default:
            return llvm::ReturnAttribute::Unspecified;
    }
}


static const Type* parseIntegerType(ProcessingState* ps)
{
    TokenIr token = ps->lexer.GetNextToken();
    std::unordered_map<std::string_view, Type*>& typesMap = ps->targetModule->types;
    auto typeIter = typesMap.find(token.tokenView);
    if(typeIter != typesMap.cend())
    {
        return typeIter->second;
    }

    Type* type = ps->targetModule->heap.allocate<Type>();
    type->type = llvm::TypeSpec::Integer;
    type->bitSize = std::stoi(token.tokenView.data() + 1 );
    type->alignment = 1;
    while (type->alignment < (type->bitSize + 7)/8)
        type->alignment <<= 1;

    typesMap[token.tokenView] = type;
    return type;
}

static const Type* parseFloatType(ProcessingState* ps)
{
    TokenIr token = ps->lexer.GetNextToken();
    auto& typesMap = ps->targetModule->types;
    auto typeIter = typesMap.find(token.tokenView);
    if (typeIter != typesMap.cend())
        return typeIter->second;

    size_t bitSize = 0;
    switch (token.kind)
    {
    case IR::TokenKind::HalfType:
    case IR::TokenKind::BFloatType: bitSize = 16; break;
    case IR::TokenKind::FloatType: bitSize = 32; break;
    case IR::TokenKind::DoubleType: bitSize = 64; break;
    case IR::TokenKind::X86FP80Type: bitSize = 80; break;
    case IR::TokenKind::FP128Type:
    case IR::TokenKind::PPCFP128Type: bitSize = 128; break;
    default:
        IssueWarning(ps->log, token, "Expected a floating-point type");
    }

    Type* type = ps->targetModule->heap.allocate<Type>();
    type->type = llvm::TypeSpec::Float;
    type->bitSize = bitSize;
    type->alignment = 1;
    while (type->alignment < (bitSize + 7) / 8)
        type->alignment <<= 1;
    typesMap[token.tokenView] = type;
    return type;
}

static const Type* parseType(ProcessingState* ps)
{
    TokenIr token = ps->lexer.PeekNextToken();

    switch (token.kind)
    {
    case IR::TokenKind::VoidType:
    {
        token = ps->lexer.GetNextToken();
        auto& typesMap = ps->targetModule->types;
        auto typeIter = typesMap.find(token.tokenView);
        if (typeIter != typesMap.cend())
            return typeIter->second;

        Type* type = ps->targetModule->heap.allocate<Type>();
        type->type = llvm::TypeSpec::Void;
        type->bitSize = 0;
        type->alignment = 1;
        typesMap[token.tokenView] = type;
        return type;
    }
    case IR::TokenKind::IntegerType: 
        return parseIntegerType(ps);
    case IR::TokenKind::HalfType:
    case IR::TokenKind::BFloatType:
    case IR::TokenKind::FloatType:
    case IR::TokenKind::DoubleType:
    case IR::TokenKind::X86FP80Type:
    case IR::TokenKind::FP128Type:
    case IR::TokenKind::PPCFP128Type:
        return parseFloatType(ps);
    default: return nullptr;
    }

    return nullptr;
}

static Instruction parseAlloca(ProcessingState* ps, const std::string_view dst)
{
    TokenIr token = ps->lexer.FetchToken(IR::TokenKind::Opcode);
    if (!std::holds_alternative<llvm::Opcode>(token.spec) ||
        std::get<llvm::Opcode>(token.spec) != llvm::Opcode::Alloca)
    {
        IssueWarning(ps->log, token, "Expected alloca opcode");
    }

    bool inalloca = false;
    token = ps->lexer.PeekNextToken();
    if (IsTokenKeyword(token, IR::Keyword::InAlloca))
    {
        ps->lexer.GetNextToken();
        inalloca = true;
    }

    const Type* allocatedType = parseType(ps);
    if (!allocatedType)
    {
        token = ps->lexer.PeekNextToken();
        IssueWarning(ps->log, token, "Unsupported alloca type");
    }

    size_t elemCount = 1;
    size_t alignment = 0;
    size_t addrSpace = 0;

    while (ps->lexer.PeekNextToken().kind == IR::TokenKind::Comma)
    {
        ps->lexer.GetNextToken();
        token = ps->lexer.PeekNextToken();

        if (token.kind == IR::TokenKind::IntegerType)
        {
            // LLVM spells the element count as a typed integer operand.
            // Unused at this point
            parseIntegerType(ps);
            token = ps->lexer.FetchToken(IR::TokenKind::IntegerLiteral);
            elemCount = std::stoull(token.tokenView.data());
            continue;
        }

        if (IsTokenKeyword(token))
        {
            switch (std::get<IR::Keyword>(token.spec))
            {
            case IR::Keyword::Align:
                ps->lexer.GetNextToken();
                token = ps->lexer.FetchToken(IR::TokenKind::IntegerLiteral);
                alignment = std::stoull(token.tokenView.data());
                continue;
            case IR::Keyword::AddrSpace:
                ps->lexer.GetNextToken();
                ps->lexer.FetchToken(IR::TokenKind::LParen);
                token = ps->lexer.FetchToken(IR::TokenKind::IntegerLiteral);
                addrSpace = std::stoull(token.tokenView.data());
                ps->lexer.FetchToken(IR::TokenKind::RParen);
                continue;
            default:
                break;
            }
        }

        IssueWarning(ps->log, token, "Unexpected alloca attribute");
    }

    Instruction inst{};
    inst.dest = dst;
    inst.opcode = llvm::Opcode::Alloca;
    inst.trt.alloca = AllocaTraits{
        inalloca,
        const_cast<Type*>(allocatedType),
        elemCount,
        alignment,
        addrSpace
    };
    return inst;
}

static Instruction parseBinary(ProcessingState* ps, const std::string_view dst)
{
    llvm::Opcode opcode = std::get<1>(ps->lexer.FetchToken(IR::TokenKind::Opcode).spec);
    bool nuw = false;
    bool nsw = false;
    TokenIr token = ps->lexer.PeekNextToken();
    if(IsTokenKeyword(token, IR::Keyword::Nuw))
    {
        ps->lexer.GetNextToken();
        nuw = true;
        token = ps->lexer.PeekNextToken();
    }

    if(IsTokenKeyword(token, IR::Keyword::Nsw))
    {
        ps->lexer.GetNextToken();
        nsw = true;
        token = ps->lexer.PeekNextToken();
    }

    const Type* type = parseType(ps);
    TokenIr operand1 = ps->lexer.GetNextToken();
    ps->lexer.ConsumeToken(IR::TokenKind::Comma);
    TokenIr operand2 = ps->lexer.GetNextToken();
    if(!IsBinaryOperand(operand1))
        IssueWarning(ps->log, operand1, "This token cannot first operand in binary expressions");

    if(!IsBinaryOperand(operand2))
        IssueWarning(ps->log, operand2, "This token cannot first operand in binary expressions");

    std::string_view src1 = operand1.tokenView;
    std::string_view src2 = operand2.tokenView;

    Instruction inst{};

    inst.dest = dst;
    inst.src1 = src1;
    inst.src2 = src2;
    inst.opcode = opcode;
    inst.trt.op = OpTraits{
                .type = type,
                .nuw = nuw,
                .nsw = nsw
            };

    return inst;
};

static Instruction parseBinaryFloat(ProcessingState* ps, const std::string_view dst)
{
    llvm::Opcode opcode = std::get<1>(ps->lexer.FetchToken(IR::TokenKind::Opcode).spec);

    uint16_t fastMathFlags = 0;
    uint16_t flag = 0;
    while ((flag = getFastMathFlag(ps->lexer.PeekNextToken())))
    {
        fastMathFlags |= flag;
        ps->lexer.GetNextToken();
    }

    const Type* type = parseType(ps);

    TokenIr operand1 = ps->lexer.GetNextToken();
    ps->lexer.ConsumeToken(IR::TokenKind::Comma);
    TokenIr operand2 = ps->lexer.GetNextToken();
    if(!IsBinaryOperand(operand1))
        IssueWarning(ps->log, operand1, "This token cannot first operand in binary expressions");

    if(!IsBinaryOperand(operand2))
        IssueWarning(ps->log, operand2, "This token cannot first operand in binary expressions");

    std::string_view src1 = operand1.tokenView;
    std::string_view src2 = operand2.tokenView;


    Instruction inst{};

    inst.dest = dst;
    inst.src1 = src1;
    inst.src2 = src2;
    inst.opcode = opcode;
    inst.trt.op = OpTraits{
                .type = type,
                .fastMathFlags = fastMathFlags
            };

    return inst;
};

static std::string_view parseMemoryValue(ProcessingState* ps)
{
    TokenIr token = ps->lexer.GetNextToken();
    if (token.kind == IR::TokenKind::LocalVariable ||
        token.kind == IR::TokenKind::GlobalVariable ||
        token.kind == IR::TokenKind::IntegerLiteral ||
        token.kind == IR::TokenKind::FloatLiteral)
        return token.tokenView;
    IssueWarning(ps->log, token, "Expected a supported memory access value");
}

static MemoryAccessTraits parseMemoryAccessTraits(ProcessingState* ps)
{
    bool isVolatile = false;
    TokenIr token = ps->lexer.PeekNextToken();
    if (IsTokenKeyword(token, IR::Keyword::Volatile))
    {
        ps->lexer.GetNextToken();
        isVolatile = true;
    }

    const Type* type = parseType(ps);
    if (!type)
    {
        token = ps->lexer.PeekNextToken();
        IssueWarning(ps->log, token, "Unsupported memory access type");
    }

    return MemoryAccessTraits{type, isVolatile, 0};
}

static size_t parseMemoryAccessAlignment(ProcessingState* ps)
{
    size_t alignment = 0;
    if (ps->lexer.PeekNextToken().kind != IR::TokenKind::Comma)
        return alignment;

    ps->lexer.GetNextToken();
    TokenIr token = ps->lexer.PeekNextToken();
    if (!IsTokenKeyword(token, IR::Keyword::Align))
        IssueWarning(ps->log, token, "Expected align after memory access comma");

    ps->lexer.GetNextToken();
    token = ps->lexer.FetchToken(IR::TokenKind::IntegerLiteral);
    alignment = std::stoull(token.tokenView.data());
    return alignment;
}

static Instruction parseStoreAccess(ProcessingState* ps)
{
    TokenIr token = ps->lexer.FetchToken(IR::TokenKind::Opcode);
    if (std::get<llvm::Opcode>(token.spec) != llvm::Opcode::Store)
        IssueWarning(ps->log, token, "Expected store opcode");

    MemoryAccessTraits traits = parseMemoryAccessTraits(ps);
    std::string_view value = parseMemoryValue(ps);
    ps->lexer.FetchToken(IR::TokenKind::Comma);
    token = ps->lexer.FetchToken(IR::TokenKind::PointerType);
    (void)token;
    std::string_view pointer = parseMemoryValue(ps);
    traits.alignment = parseMemoryAccessAlignment(ps);

    Instruction inst{};
    inst.src1 = value;
    inst.src2 = pointer;
    inst.opcode = llvm::Opcode::Store;
    inst.trt.memoryAccess = traits;
    return inst;
}

static Instruction parseLoadAccess(ProcessingState* ps, const std::string_view dst)
{
    TokenIr token = ps->lexer.FetchToken(IR::TokenKind::Opcode);
    if (std::get<llvm::Opcode>(token.spec) != llvm::Opcode::Load)
        IssueWarning(ps->log, token, "Expected load opcode");

    MemoryAccessTraits traits = parseMemoryAccessTraits(ps);
    ps->lexer.FetchToken(IR::TokenKind::Comma);
    token = ps->lexer.FetchToken(IR::TokenKind::PointerType);
    (void)token;
    std::string_view pointer = parseMemoryValue(ps);
    traits.alignment = parseMemoryAccessAlignment(ps);

    Instruction inst{};
    inst.dest = dst;
    inst.src1 = pointer;
    inst.opcode = llvm::Opcode::Load;
    inst.trt.memoryAccess = traits;
    return inst;
}

static Instruction parseBranch(ProcessingState* ps)
{
    TokenIr token = ps->lexer.FetchToken(IR::TokenKind::Opcode);
    if (std::get<llvm::Opcode>(token.spec) != llvm::Opcode::Br)
        IssueWarning(ps->log, token, "Expected br opcode");

    Instruction inst{};
    inst.opcode = llvm::Opcode::Br;

    token = ps->lexer.PeekNextToken();
    if (token.kind == IR::TokenKind::IntegerType)
    {
        const Type* conditionType = parseIntegerType(ps);
        if (conditionType->bitSize != 1)
            IssueWarning(ps->log, token, "Conditional branch condition must have type i1");

        inst.dest = parseMemoryValue(ps);
        ps->lexer.FetchToken(IR::TokenKind::Comma);
        ps->lexer.FetchToken(IR::TokenKind::LabelType);
        inst.src1 = parseMemoryValue(ps);
        ps->lexer.FetchToken(IR::TokenKind::Comma);
        ps->lexer.FetchToken(IR::TokenKind::LabelType);
        inst.src2 = parseMemoryValue(ps);
        return inst;
    }

    if (token.kind != IR::TokenKind::LabelType)
        IssueWarning(ps->log, token, "Expected i1 condition or label type after br");

    ps->lexer.GetNextToken();
    inst.src1 = parseMemoryValue(ps);
    return inst;
}

static Instruction parseReturn(ProcessingState* ps)
{
    TokenIr token = ps->lexer.FetchToken(IR::TokenKind::Opcode);
    if (std::get<llvm::Opcode>(token.spec) != llvm::Opcode::Ret)
        IssueWarning(ps->log, token, "Expected ret opcode");

    Instruction inst{};
    inst.opcode = llvm::Opcode::Ret;

    const Type* returnType = parseType(ps);
    if (!returnType)
        IssueWarning(ps->log, token, "Expected return type or void after ret");
    if (returnType->type == llvm::TypeSpec::Void)
        return inst;

    inst.trt.op.type = returnType;
    inst.src1 = parseMemoryValue(ps);
    return inst;
}

static Instruction parseCast(ProcessingState* ps, const std::string_view dst)
{
    TokenIr token = ps->lexer.FetchToken(IR::TokenKind::Opcode);
    llvm::Opcode opcode = std::get<llvm::Opcode>(token.spec);
    bool nuw = false;
    bool nsw = false;
    uint16_t fastMathFlags = 0;

    if (opcode == llvm::Opcode::Trunc)
    {
        token = ps->lexer.PeekNextToken();
        if (IsTokenKeyword(token, IR::Keyword::Nuw))
        {
            ps->lexer.GetNextToken();
            nuw = true;
        }
        else if (IsTokenKeyword(token, IR::Keyword::Nsw))
        {
            ps->lexer.GetNextToken();
            nsw = true;
        }

    }
    else if (opcode == llvm::Opcode::FPTrunc || opcode == llvm::Opcode::FPExt)
    {
        uint16_t flag = getFastMathFlag(ps->lexer.PeekNextToken());
        if (flag != 0)
        {
            fastMathFlags |= flag;
            ps->lexer.GetNextToken();
        }
    }

    const Type* sourceType = parseType(ps);
    if (!sourceType)
    {
        token = ps->lexer.PeekNextToken();
        IssueWarning(ps->log, token, "Unsupported cast source type");
    }

    std::string_view source = parseMemoryValue(ps);
    token = ps->lexer.PeekNextToken();
    if (!IsTokenKeyword(token, IR::Keyword::To))
        IssueWarning(ps->log, token, "Expected to in cast instruction");
    ps->lexer.GetNextToken();

    const Type* destinationType = parseType(ps);
    if (!destinationType)
    {
        token = ps->lexer.PeekNextToken();
        IssueWarning(ps->log, token, "Unsupported cast destination type");
    }

    Instruction inst{};
    inst.dest = dst;
    inst.src1 = source;
    inst.opcode = opcode;
    inst.trt.cast = CastTraits{
        sourceType,
        destinationType,
        nuw,
        nsw,
        fastMathFlags
    };
    return inst;
}

static Instruction parseInstruction(ProcessingState* ps)
{
    std::string_view dest = "";
    TokenIr token = ps->lexer.PeekNextToken();
    if(token.kind == IR::TokenKind::LocalVariable)
    {
        ps->lexer.GetNextToken();
        dest = token.tokenView;
        ps->lexer.ConsumeToken(IR::TokenKind::Equal);
        token = ps->lexer.PeekNextToken();
    }

    llvm::Opcode opcode = std::get<1>(token.spec);
    switch (opcode)
    {
    case llvm::Opcode::Alloca: 
        return parseAlloca(ps, dest);
    case llvm::Opcode::Add:
    case llvm::Opcode::Sub:
    case llvm::Opcode::Mul:
    case llvm::Opcode::UDiv:
    case llvm::Opcode::SDiv:
    case llvm::Opcode::URem:
    case llvm::Opcode::SRem:
    case llvm::Opcode::Shl:
    case llvm::Opcode::LShr:
    case llvm::Opcode::AShr:
    case llvm::Opcode::And:
    case llvm::Opcode::Or:
    case llvm::Opcode::Xor:
        return parseBinary(ps, dest);
    case llvm::Opcode::FAdd:
    case llvm::Opcode::FSub:
    case llvm::Opcode::FMul:
    case llvm::Opcode::FDiv:
    case llvm::Opcode::FRem:
        return parseBinaryFloat(ps, dest);
    case llvm::Opcode::Store:
        return parseStoreAccess(ps);
    case llvm::Opcode::Load:
        return parseLoadAccess(ps, dest);
    case llvm::Opcode::Br:
        return parseBranch(ps);
    case llvm::Opcode::Ret:
        return parseReturn(ps);
    case llvm::Opcode::Trunc:
    case llvm::Opcode::ZExt:
    case llvm::Opcode::SExt:
    case llvm::Opcode::FPTrunc:
    case llvm::Opcode::FPExt:
    case llvm::Opcode::FPToUI:
    case llvm::Opcode::FPToSI:
    case llvm::Opcode::UIToFP:
    case llvm::Opcode::SIToFP:
        return parseCast(ps, dest);
    default:
        IssueWarning(ps->log, token, "Unsupported opcode \n");
        break;
    }
    return {};
}

static void addCodeBlock(ProcessingState* ps, 
                         FunctionGraph* fg, 
                         const std::string_view& blockName,
                         const std::vector<Instruction>& inst)
{
    CodeBlock* block = ps->targetModule->heap.allocate<CodeBlock>();
    block->name = blockName;
    block->instructionCount = inst.size();
    block->instArray = ps->targetModule->heap.allocateArray<Instruction>(inst.size());
    memcpy(block->instArray, inst.data(), sizeof(Instruction) * inst.size());

    fg->codeBlocks.push_back(block);
}
static void parseFunctionBody(ProcessingState* ps, FunctionGraph* fg)
{
    TokenIr token = ps->lexer.PeekNextToken();
    std::vector<Instruction> instVec;
    instVec.reserve(100);
    std::string_view blockName = ".block0";
    if(token.kind == IR::TokenKind::Label)
    {
        ps->lexer.GetNextToken();
        blockName = token.tokenView;
        token = ps->lexer.PeekNextToken();
    }

    while (!ps->lexer.IsNextToken(IR::TokenKind::RBrace))
    {
        Instruction inst = parseInstruction(ps);
        instVec.push_back(inst);
        if(ps->lexer.IsNextToken(IR::TokenKind::Identifier))
        {
            addCodeBlock(ps, fg, blockName, instVec);
            instVec.clear();
            token = ps->lexer.GetNextToken();
            blockName = token.tokenView;
            ps->lexer.ConsumeToken(IR::TokenKind::Colon);
        }
    }

    if (!instVec.empty())
        addCodeBlock(ps, fg, blockName, instVec);

}

static FunctionGraph parseFunctionGraph(ProcessingState* ps)
{
    FunctionGraph graph;

    ps->lexer.ConsumeToken(IR::TokenKind::Keyword);
    TokenIr token = ps->lexer.GetNextToken();

    graph.linkage = isLinkage(token);
    if(graph.linkage != llvm::Linkage::Unspecified)
    {
        token = ps->lexer.GetNextToken();
    }

    graph.preemptionSpec = isPreemptionSpecifier(token);
    if(graph.preemptionSpec != llvm::PreemptionSpecifier::Unspecified)
    {
        token = ps->lexer.GetNextToken();
    }

    graph.visibility = isVisibility(token);
    if(graph.visibility != llvm::Visibility::Unspecified)
    {
        token = ps->lexer.GetNextToken();
    }

    graph.dllStorageClass = isDLLStorageClass(token);
    if(graph.dllStorageClass != llvm::DLLStorageClass::Unspecified)
    {
        token = ps->lexer.GetNextToken();
    }

    graph.callingConvention = isCallingConvention(token);
    if(graph.callingConvention != llvm::CallingConvention::Unspecified)
    {
        token = ps->lexer.GetNextToken();
    }

    graph.returnAttribute = isReturnAttribute(token);
    if(graph.returnAttribute != llvm::ReturnAttribute::Unspecified)
    {
        token = ps->lexer.GetNextToken();
    }

    ps->lexer.Putback(token);
    graph.returnType = parseType(ps);
    if(!graph.returnType)
    {
        IssueWarning(ps->log, token, "Function does not return type");
    }
    
    token = ps->lexer.GetNextToken();
    graph.fnName=token.tokenView;
    if(token.kind != IR::TokenKind::GlobalVariable ||
       token.tokenView.size() == 1)
    {
        IssueWarning(ps->log, token, "Expected token to be variable");
    }

    token = ps->lexer.GetNextToken();
    if(token.kind == IR::TokenKind::LParen)
    {
        // dont support param parsing for now
        ps->lexer.ConsumeToken(IR::TokenKind::RParen);
        token = ps->lexer.GetNextToken();
    }

    if(token.kind == IR::TokenKind::Hash)
    {
        ps->lexer.ConsumeToken(IR::TokenKind::IntegerLiteral);
        token = ps->lexer.GetNextToken();
    }

    if(token.kind != IR::TokenKind::LBrace)
    {
        printf("Function body does not exist \n");
        exit(-1);
    }
    parseFunctionBody(ps, &graph);
    ps->lexer.ConsumeToken(IR::TokenKind::RBrace);


    return graph;
}

static Attributtes parseAttributes(ProcessingState* ps)
{
    TokenIr token = ps->lexer.GetNextToken(); // attributes
    token = ps->lexer.GetNextToken();
    if (token.kind != IR::TokenKind::Hash)
        IssueWarning(ps->log, token, "Expected attribute group index");

    token = ps->lexer.GetNextToken();
    if (token.kind != IR::TokenKind::IntegerLiteral)
        IssueWarning(ps->log, token, "Expected integer attribute group index");

    Attributtes attrs{};
    try
    {
        attrs.attrIdx = std::stoull(std::string(token.tokenView));
    }
    catch (...)
    {
        IssueWarning(ps->log, token, "Invalid attribute group index");
    }

    token = ps->lexer.GetNextToken();
    if (token.kind != IR::TokenKind::Equal)
        IssueWarning(ps->log, token, "Expected '=' after attribute group index");
    token = ps->lexer.GetNextToken();
    if (token.kind != IR::TokenKind::LBrace)
        IssueWarning(ps->log, token, "Expected '{' before attribute group contents");

    while (true)
    {
        token = ps->lexer.GetNextToken();
        if (token.kind == IR::TokenKind::RBrace)
            break;
        if (token.kind == IR::TokenKind::EndOfFile)
            IssueWarning(ps->log, token, "Unterminated attribute group");

        if (token.kind != IR::TokenKind::Keyword &&
            token.kind != IR::TokenKind::Identifier &&
            token.kind != IR::TokenKind::StringConstant)
            IssueWarning(ps->log, token, "Expected attribute name");

        const std::string_view key = token.tokenView;
        TokenIr separator = ps->lexer.GetNextToken();
        if (separator.kind == IR::TokenKind::Equal)
        {
            TokenIr value = ps->lexer.GetNextToken();
            if (value.kind != IR::TokenKind::Keyword &&
                value.kind != IR::TokenKind::Identifier &&
                value.kind != IR::TokenKind::IntegerLiteral &&
                value.kind != IR::TokenKind::StringConstant)
                IssueWarning(ps->log, value, "Expected attribute value");
            attrs.values.insert_or_assign(key, value.tokenView);
        }
        else
        {
            attrs.opts.emplace(key);
            ps->lexer.Putback(separator);
        }
    }
    return attrs;
}

static ComponentLlvm parseComponent(ProcessingState* ps)
{
    TokenIr token = ps->lexer.PeekNextToken();
    if (IsTokenKeyword(token, IR::Keyword::Define))
    {
        return parseFunctionGraph(ps);
    }
    else if(IsTokenKeyword(token, IR::Keyword::Attributes))
    {
        return parseAttributes(ps);
    }
    IssueWarning(ps->log, token, "Unsupported component");
    return {};
}


Module* loadModule(std::string_view ir)
{
    Module* module = new Module{
                    .heap = PagedHeap(10), 
                    .sourceView = ir};

    ProcessingState ps{module, LexerLlvm{ir}, Logger(nullptr, "LlvmModule")};

    while (!ps.lexer.IsNextToken(IR::TokenKind::EndOfFile))
    {
        ComponentLlvm component = parseComponent(&ps);
        if(std::holds_alternative<FunctionGraph>(component))
        {
            module->functions.push_back(std::get<2>(component));
        }
        else if(std::holds_alternative<Variable>(component))
        {
            module->variables.push_back(std::get<1>(component));
        }
        else if(std::holds_alternative<Attributtes>(component))
        {
            module->attrs.push_back(std::get<Attributtes>(component));
        }
        else
        {
            break;
        }
    }
    
    return module;
}


}