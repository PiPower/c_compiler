#include "LexerLlvm.hpp"

static constexpr const char* KeywordNames[] =
{
    // Boolean / declarations
    "true", "false", "declare", "define", "global", "constant",

    // Linkage / visibility
    "dso_local", "dso_preemptable",
    "private", "internal", "available_externally",
    "linkonce", "linkonce_odr", "weak", "weak_odr",
    "appending", "dllimport", "dllexport", "common",
    "default", "hidden", "protected",
    "unnamed_addr", "local_unnamed_addr",
    "externally_initialized", "extern_weak", "external",
    "thread_local", "localdynamic", "initialexec", "localexec",

    // Constants
    "zeroinitializer", "undef", "null", "none", "poison",

    // Miscellaneous
    "to", "caller", "within", "from",
    "tail", "musttail", "notail",
    "target", "triple", "source_filename",
    "unwind", "datalayout",
    "volatile", "atomic", "unordered", "monotonic",
    "acquire", "release", "acq_rel", "seq_cst", "syncscope",

    // Fast math
    "nnan", "ninf", "nsz", "arcp", "contract",
    "reassoc", "afn", "fast",

    // Integer flags
    "nuw", "nsw", "nusw", "exact", "disjoint",
    "inbounds", "nneg", "same_sign", "inrange",

    // Module-level
    "addrspace", "section", "partition", "code_model",
    "alias", "ifunc", "module", "asm", "sideeffect",
    "inteldialect", "gc", "prefix", "prologue",

    // Sanitizers
    "nosanitize_address",
    "nosanitize_hwaddress",
    "sanitize_address_dyninit",

    // Calling conventions
    "ccc", "fastcc", "coldcc", "cfguard_checkcc",
    "x86_stdcallcc", "x86_fastcallcc",
    "x86_thiscallcc", "x86_vectorcallcc",
    "arm_apcscc", "arm_aapcscc", "arm_aapcs_vfpcc",
    "aarch64_vector_pcs", "aarch64_sve_vector_pcs",
    "aarch64_sme_preserve_most_from_x0",
    "aarch64_sme_preserve_most_from_x1",
    "aarch64_sme_preserve_most_from_x2",
    "msp430_intrcc", "avr_intrcc", "avr_signalcc",
    "ptx_kernel", "ptx_device",
    "spir_kernel", "spir_func", "intel_ocl_bicc",
    "x86_64_sysvcc", "win64cc", "x86_regcallcc",
    "swiftcc", "swifttailcc", "anyregcc",
    "preserve_mostcc", "preserve_allcc", "preserve_nonecc",
    "ghccc", "x86_intrcc", "hhvmcc", "hhvm_ccc",
    "cxx_fast_tlscc",
    "amdgpu_vs", "amdgpu_ls", "amdgpu_hs",
    "amdgpu_es", "amdgpu_gs", "amdgpu_ps",
    "amdgpu_cs", "amdgpu_cs_chain",
    "amdgpu_cs_chain_preserve", "amdgpu_kernel",
    "amdgpu_gfx", "amdgpu_gfx_whole_wave",
    "tailcc", "m68k_rtdcc", "graalcc",
    "riscv_vector_cc", "riscv_vls_cc",
    "cheriot_compartment_callcc",
    "cheriot_compartment_calleecc",
    "cheriot_library_callcc",
    "cc", "c",

    // Attribute-list framing
    "attributes", "sync", "async",

    // Function / parameter attributes
    "align", "alignstack", "allocalign", "allockind",
    "allocptr", "allocsize", "alwaysinline",
    "builtin", "byref", "byval", "captures", "cold",
    "convergent", "coro_elide_safe",
    "coro_only_destroy_when_complete",
    "dead_on_return", "dead_on_unwind",
    "dereferenceable", "dereferenceable_or_null",
    "disable_sanitizer_instrumentation",
    "elementtype", "fn_ret_thunk_extern", "hot",
    "hybrid_patchable", "immarg", "inalloca",
    "initializes", "inlinehint", "inreg", "jumptable",
    "memory", "minsize", "mustprogress", "naked", "nest",
    "noalias", "nobuiltin", "nocallback", "nocf_check",
    "no_create_undef_or_poison", "no_divergence_source",
    "noduplicate", "noext", "nofpclass", "nofree",
    "noimplicitfloat", "noinline", "nomerge",
    "nonlazybind", "nonnull", "noprofile", "norecurse",
    "noredzone", "noreturn", "nosanitize_bounds",
    "nosanitize_coverage", "nosync", "noundef", "nounwind",
    "null_pointer_is_valid", "optdebug", "optforfuzzing",
    "optnone", "optsize", "preallocated",
    "presplitcoroutine", "range", "readnone", "readonly",
    "returned", "returns_twice", "safestack",
    "sanitize_address", "sanitize_alloc_token",
    "sanitize_hwaddress", "sanitize_memory",
    "sanitize_memtag", "sanitize_numerical_stability",
    "sanitize_realtime", "sanitize_realtime_blocking",
    "sanitize_thread", "sanitize_type",
    "shadowcallstack", "signext", "skipprofile",
    "speculatable", "speculative_load_hardening",
    "sret", "ssp", "sspreq", "sspstrong", "strictfp",
    "swiftasync", "swifterror", "swiftself",
    "uwtable", "vscale_range", "willreturn",
    "writable", "writeonly", "zeroext",

    // Memory effects
    "read", "write", "readwrite", "argmem",
    "targetmem0", "targetmem1", "inaccessiblemem",
    "errnomem", "argmemonly", "inaccessiblememonly",
    "inaccessiblemem_or_argmemonly", "nocapture",

    // Capture components
    "address", "address_is_null", "provenance",
    "read_provenance",

    // NoFPClass components
    "all", "nan", "snan", "qnan", "inf", "pinf",
    "norm", "nnorm", "pnorm", "nsub", "psub",
    "zero", "nzero", "pzero",

    // Types / comdat
    "type", "opaque", "comdat",
    "any", "exactmatch", "largest",
    "noduplicates", "samesize",

    // Comparison predicates
    "eq", "ne",
    "slt", "sgt", "sle", "sge",
    "ult", "ugt", "ule", "uge",
    "oeq", "one", "olt", "ogt", "ole", "oge",
    "ord", "uno", "ueq", "une",

    // Atomic RMW operations
    "xchg", "nand", "max", "min", "umax", "umin",
    "fmax", "fmin", "fmaximum", "fminimum",
    "uinc_wrap", "udec_wrap", "usub_cond", "usub_sat",

    // Constant expressions
    "splat", "vscale", "x",
    "blockaddress", "dso_local_equivalent",
    "nocfi", "ptrauth",

    // Metadata / use lists
    "distinct", "uselistorder", "uselistorder_bb",

    // Exception handling
    "personality", "cleanup", "catch", "filter",

    // Summary index tokens
    "path", "hash", "gv", "guid", "name",
    "summaries", "flags", "blockcount",
    "linkage", "visibility", "noteligibletoimport",
    "live", "dso_local", "canautohide",
    "importtype", "definition", "declaration",
    "function", "insts", "funcflags",
    "readnone", "readonly",
    "norecurse", "returndoesnotalias",
    "noinline", "alwaysinline",
    "nounwind", "maythrow", "hasunknowncall",
    "mustbeunreachable", "calls", "callee",
    "params", "param", "hotness", "unknown",
    "critical", "relbf", "variable", "vtablefuncs",
    "virtfunc", "aliasee", "refs", "typeidinfo",
    "typetests", "typetestassumevfuncs",
    "typecheckedloadvfuncs",
    "typetestassumeconstvfuncs",
    "typecheckedloadconstvfuncs",
    "vfuncid", "offset", "args", "typeid",
    "typeidcompatiblevtable", "summary",
    "typetestres", "kind", "unsat", "bytearray",
    "inline", "single", "allones", "sizem1bitwidth",
    "alignlog2", "sizem1", "bitmask", "inlinebits",
    "vcallvisibility", "wpdresolutions", "wpdres",
    "indir", "singleimpl", "branchfunnel",
    "singleimplname", "resbyarg", "byarg",
    "uniformretval", "uniqueretval", "virtualconstprop",
    "info", "byte", "bit", "varflags", "callsites",
    "clones", "stackids", "allocs", "versions",
    "memprof", "notcold"
};

static constexpr const char* OpcodeNames[] = {
    // Unary
    "fneg",

    // Integer arithmetic
    "add", "sub", "mul", "udiv", "sdiv", "urem", "srem",
    "shl", "lshr", "ashr", "and", "or", "xor",

    // Floating-point arithmetic
    "fadd", "fsub", "fmul", "fdiv", "frem",

    // Comparisons
    "icmp", "fcmp",

    // Casts
    "trunc", "zext", "sext", "fptrunc", "fpext", "uitofp",
    "sitofp", "fptoui", "fptosi", "inttoptr", "ptrtoaddr",
    "ptrtoint", "bitcast", "addrspacecast",

    // Other
    "phi", "call", "select", "va_arg", "landingpad",

    // Terminators
    "ret", "br", "switch", "indirectbr", "invoke", "resume",
    "unreachable", "cleanupret", "catchret", "catchswitch",
    "catchpad", "cleanuppad", "callbr",

    // Memory
    "alloca", "load", "store", "cmpxchg", "atomicrmw",
    "fence", "getelementptr",

    // Vector / aggregate
    "extractelement", "insertelement", "shufflevector",
    "extractvalue", "insertvalue", "freeze"
};

LexerLlvm::LexerLlvm(std::string_view baseFile)
:
tmp(IR::TokenKind::Unused), baseFile(baseFile), curr(0), currLine(0), offset(0)
{
    keywords.reserve(std::size(KeywordNames) * 5); // allocate some extra space for better hashing
    opcodes.reserve(std::size(OpcodeNames) * 5);
    for (size_t i = 0; i < std::size(KeywordNames); ++i)
    {
        keywords.emplace(KeywordNames[i], static_cast<IR::Keyword>(i));
    }

    for (size_t i = 0; i < std::size(OpcodeNames); ++i)
    {
        opcodes.emplace(OpcodeNames[i], static_cast<llvm::Opcode>(i) );
    }
}

void LexerLlvm::Putback(TokenIr token) 
{
    putback.push(token);
}

bool LexerLlvm::IsHorizontalWhiteSpace(char C)
{
    return C == ' ' || C == '\v' || C == '\f' || C == '\t'; 
}

bool LexerLlvm::IsVerticalWhiteSpace(char C)
{
     return C == '\n' || C == '\r';
}

TokenIr LexerLlvm::GetNextToken()
{
    if(putback.size() > 0 )
    {
        TokenIr out = putback.front();
        putback.pop();
        return out;
    }

    if(tmp.kind != IR::TokenKind::Unused)
    {
        TokenIr out = tmp;
        tmp = {};
        tmp.kind = IR::TokenKind::Unused;
        return out;
    }

    return GetNextTokenInternal();
}

TokenIr LexerLlvm::GetNextTokenInternal() 
{
    if(baseFile.size() <= curr)
    {
        return TokenIr{IR::TokenKind::EndOfFile};
    }
    char C = baseFile.at(curr);
    while (IsVerticalWhiteSpace(C) || IsHorizontalWhiteSpace(C)) 
    {
        offset++;
        if(IsVerticalWhiteSpace(C))
        {
            currLine++;
            offset = 0;
        }
        curr++;
        C = baseFile.at(curr);

        if(baseFile.size() <= curr)
        {
            return TokenIr{IR::TokenKind::EndOfFile};
        }
    }

    switch (C)
    {
    case '"':
    {
        const size_t start = curr + 1;
        size_t end = start;
        while (end < baseFile.size())
        {
            if (baseFile[end] == '"' && (end == start || baseFile[end - 1] != '\\'))
                break;
            end++;
        }
        if (end == baseFile.size())
        {
            printf("Unterminated string constant\n");
            exit(-1);
        }
        TokenIr token{IR::TokenKind::StringConstant};
        token.tokenView = baseFile.substr(start, end - start);
        token.line = currLine;
        token.offset = offset;
        offset += static_cast<uint32_t>(end - curr + 1);
        curr = end + 1;
        return token;
    }
    case '.':
        if (baseFile.substr(curr, 3) == "...")
        {
            TokenIr token{IR::TokenKind::DotDotDot};
            token.tokenView = baseFile.substr(curr, 3);
            token.line = currLine;
            token.offset = offset;
            curr += 3;
            offset += 3;
            return token;
        }
        break;
    case '=': return TokenIr{IR::TokenKind::Equal, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case ',': return TokenIr{IR::TokenKind::Comma, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '*': return TokenIr{IR::TokenKind::Star, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '[': return TokenIr{IR::TokenKind::LSquare, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case ']': return TokenIr{IR::TokenKind::RSquare, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '{': return TokenIr{IR::TokenKind::LBrace, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '}': return TokenIr{IR::TokenKind::RBrace, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '<': return TokenIr{IR::TokenKind::Less, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '>': return TokenIr{IR::TokenKind::Greater, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '(': return TokenIr{IR::TokenKind::LParen, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case ')': return TokenIr{IR::TokenKind::RParen, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '!': return TokenIr{IR::TokenKind::Exclaim, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '|': return TokenIr{IR::TokenKind::Bar, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case ':': return TokenIr{IR::TokenKind::Colon, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '#': return TokenIr{IR::TokenKind::Hash, {}, baseFile.substr(curr++, 1), currLine, offset++};
    case '@':
    case '%':
        return Identifier();
    case '-':
        if(curr + 1 >= baseFile.size() || !IsDigit(baseFile[curr + 1]))
        {
            printf("- is not supported character\n");
            exit(-1);
        }
        return Constant();
    case '0':
        if (curr + 1 < baseFile.size() &&
            (baseFile[curr + 1] == 'x' || baseFile[curr + 1] == 'X'))
        {
            return ConstantFloat();
        }
        return Constant();
    case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
        return Constant();
    default:
        break;
    }

    return KeywordToken();
}

TokenIr LexerLlvm::PeekNextToken()
{
    if(putback.size() > 0 )
    {
        return putback.front();
    }

    if(tmp.kind == IR::TokenKind::Unused)
    {
        tmp = GetNextToken();
    }
    return tmp;
}

bool LexerLlvm::IsNextToken(IR::TokenKind kind)
{
    TokenIr token = PeekNextToken();
    return token.kind == kind;
}

TokenIr LexerLlvm::Identifier()
{
    TokenIr token;
    token.kind = baseFile.at(curr) == '@' ?
                 IR::TokenKind::GlobalVariable : IR::TokenKind::LocalVariable;
    token.line = currLine;
    token.offset = offset;

    size_t base = curr;
    curr++;
    char C = baseFile.at(curr);

    if(curr >= baseFile.size() || !(IsAlpha(C) || C =='$' || C=='.' || C=='_' ))
    {
        // possibly unnamed variable
        while (curr < baseFile.size() && 
               IsDigit(baseFile.at(curr)))
        {curr++;}
        goto leave;
    }

    while ( IsAlpha(C) || IsDigit(C) || C =='$' || C=='.' || C=='_')
    {
        curr++;
        if(curr >= baseFile.size())
        {
            break;
        }
        C = baseFile.at(curr);
    }
leave:
    token.tokenView = baseFile.substr(base, curr - base);
    return token;
}

TokenIr LexerLlvm::KeywordToken()
{
    TokenIr token;
    token.kind = IR::TokenKind::Identifier;
    token.line = currLine;
    token.offset = offset;

    size_t keywordSpan = 1;
    while (curr + keywordSpan < baseFile.size() &&
           (IsDigit(baseFile.at(curr + keywordSpan)) ||
            IsAlpha(baseFile.at(curr + keywordSpan)) || 
            baseFile.at(curr + keywordSpan) == '_') )
    {
        keywordSpan++;
    }
    token.tokenView = baseFile.substr(curr, keywordSpan);
    if (token.tokenView == "x86_fp80" ||
        token.tokenView == "ppc_fp128")
    {
        keywordSpan = 8;
        token.tokenView = baseFile.substr(curr, keywordSpan);
    }
    if (token.tokenView == "half" || token.tokenView == "bfloat" ||
        token.tokenView == "float" || token.tokenView == "double" ||
        token.tokenView == "x86_fp80" || token.tokenView == "fp128" ||
        token.tokenView == "ppc_fp128")
    {
        curr += keywordSpan;
        offset += keywordSpan;
        if (token.tokenView == "half") token.kind = IR::TokenKind::HalfType;
        else if (token.tokenView == "bfloat") token.kind = IR::TokenKind::BFloatType;
        else if (token.tokenView == "float") token.kind = IR::TokenKind::FloatType;
        else if (token.tokenView == "double") token.kind = IR::TokenKind::DoubleType;
        else if (token.tokenView == "x86_fp80") token.kind = IR::TokenKind::X86FP80Type;
        else if (token.tokenView == "fp128") token.kind = IR::TokenKind::FP128Type;
        else token.kind = IR::TokenKind::PPCFP128Type;
        return token;
    }
    if (token.tokenView == "ptr")
    {
        curr += keywordSpan;
        offset += keywordSpan;
        token.kind = IR::TokenKind::PointerType;
        return token;
    }
    if (token.tokenView == "label")
    {
        curr += keywordSpan;
        offset += keywordSpan;
        token.kind = IR::TokenKind::LabelType;
        return token;
    }
    if(token.tokenView[0] == 'i')
    {
        token.tokenView = baseFile.substr(curr, keywordSpan);
        curr += keywordSpan;
        offset += keywordSpan;
        token.kind = IR::TokenKind::IntegerType;
        return token;
    }

    curr += keywordSpan;
    offset += keywordSpan;
    if (token.tokenView == "void")
    {
        token.kind = IR::TokenKind::VoidType;
        return token;
    }
    auto iterKw = keywords.find(token.tokenView);
    if(iterKw != keywords.cend())
    {
        token.kind = IR::TokenKind::Keyword;
        token.spec = iterKw->second;
        return token;
    }

    auto iterOp = opcodes.find(token.tokenView);
    if(iterOp != opcodes.cend())
    {
        token.kind = IR::TokenKind::Opcode;
        token.spec = iterOp->second;
        return token;
    }

    return token;
}

TokenIr LexerLlvm::Constant()
{
    size_t span = 1;
    while (curr + span < baseFile.size() && IsDigit(baseFile[curr + span]))
    {
        span++;
    }
    if(curr + span < baseFile.size() && baseFile.at(curr + span) == '.')
    {
        printf("Float are not supported by llvm lexer \n");
        exit(-1);
    }
    TokenIr out = {};
    out.kind = IR::TokenKind::IntegerLiteral;
    out.line = currLine;
    out.offset = offset;
    out.tokenView = baseFile.substr(curr, span);
    curr += span;
    offset += span;
    return out;
}

TokenIr LexerLlvm::ConstantFloat()
{
    const size_t start = curr;
    size_t span = 2; // 0x prefix
    if(curr + span < baseFile.size() &&
       (baseFile[curr + span] == 'K' || baseFile[curr + span] == 'k' ) )
    {
        span++; // 0xK prefix
    }
    while (curr + span < baseFile.size())
    {
        const char c = baseFile[curr + span];
        const bool isHexDigit = IsDigit(c) || 
                                ('a' <= c && c <= 'f') || 
                                ('A' <= c && c <= 'F');
        if (!isHexDigit)
        {
            break;
        }
        span++;
    }

    if (span == 2)
    {
        return TokenIr{IR::TokenKind::Error, {}, baseFile.substr(start, span), currLine, offset};
    }

    TokenIr out{};
    out.kind = IR::TokenKind::FloatLiteral;
    out.line = currLine;
    out.offset = offset;
    out.tokenView = baseFile.substr(start, span);
    curr += span;
    offset += span;
    return out;
}

bool LexerLlvm::ConsumeToken(IR::TokenKind kind)
{
    TokenIr token = GetNextToken();
    if(token.kind != kind)
    {
        return false;
    }
    return true;
}

TokenIr LexerLlvm::FetchToken(IR::TokenKind kind)
{
    TokenIr token = GetNextToken();
    if(token.kind != kind)
    {
        printf("Unexpected token has been fetched \n");
        printf("Token position: line %u, offset %u\n", token.line, token.offset);
        exit(-1);
    }
    return token;
}

bool LexerLlvm::IsAlpha(const char &c)
{
    return ('A' <= c  && c <= 'Z') || ('a' <= c  && c <= 'z' );
}

bool LexerLlvm::IsDigit(const char c)
{
    return '0' <= c  && c <= '9';
}
