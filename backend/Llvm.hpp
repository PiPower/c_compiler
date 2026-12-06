#pragma once 

#pragma once

#include <cstdint>
#include <string>
#include <variant>

namespace IR
{
    enum class TokenKind : uint16_t
    {
        // Special
        EndOfFile,
        Error,
        Unused,
        // Punctuation
        DotDotDot,     
        Equal,          
        Comma,         
        Star,           
        LSquare,       
        RSquare,        
        LBrace,        
        RBrace,       
        Less,           
        Greater,        
        LParen,         
        RParen,        
        Exclaim,       
        Bar,            
        Colon,          
        Hash,           

        // Payload-bearing token categories
        Label,
        GlobalVariable,
        GlobalVariableID,
        LocalVariable,
        LocalVariableID,
        ComdatVariable,
        MetadataVariable,
        StringConstant,
        AttributeGroupID,
        SummaryID,

        // Debug information token categories
        DwarfTag,
        DwarfAttributeEncoding,
        DwarfVirtuality,
        DwarfLanguage,
        DwarfSourceLanguageName,
        DwarfCallingConvention,
        DwarfOperation,
        DwarfMacinfo,
        DwarfEnumKind,
        DebugFlag,
        DebugSubprogramFlag,
        ChecksumKind,
        EmissionKind,
        NameTableKind,
        FixedPointKind,
        DebugRecordType,
        SpecializedMetadata,

        // Types
        IntegerType,    // i1, i8, i32, i64, ...
        VoidType,
        LabelType,
        MetadataType,
        TokenType,
        HalfType,
        BFloatType,
        FloatType,
        DoubleType,
        X86FP80Type,
        FP128Type,
        PPCFP128Type,
        X86AMXType,
        WasmExnRefType,
        PointerType,

        // Numeric literals
        IntegerLiteral,
        FloatLiteral,
        FloatHexLiteral,
        APFloat,
        APSInt,

        // Keyword and opcode categories
        Keyword,
        Opcode
    };

    enum class Opcode : uint16_t
    {
        // Unary
        FNeg,

        // Integer arithmetic
        Add,
        Sub,
        Mul,
        UDiv,
        SDiv,
        URem,
        SRem,
        Shl,
        LShr,
        AShr,
        And,
        Or,
        Xor,

        // Floating-point arithmetic
        FAdd,
        FSub,
        FMul,
        FDiv,
        FRem,

        // Comparisons
        ICmp,
        FCmp,

        // Casts
        Trunc,
        ZExt,
        SExt,
        FPTrunc,
        FPExt,
        UIToFP,
        SIToFP,
        FPToUI,
        FPToSI,
        IntToPtr,
        PtrToAddr,
        PtrToInt,
        BitCast,
        AddrSpaceCast,

        // Other
        Phi,
        Call,
        Select,
        VAArg,
        LandingPad,

        // Terminators
        Ret,
        Br,
        Switch,
        IndirectBr,
        Invoke,
        Resume,
        Unreachable,
        CleanupRet,
        CatchRet,
        CatchSwitch,
        CatchPad,
        CleanupPad,
        CallBr,

        // Memory
        Alloca,
        Load,
        Store,
        AtomicCmpXchg,
        AtomicRMW,
        Fence,
        GetElementPtr,

        // Vector / aggregate
        ExtractElement,
        InsertElement,
        ShuffleVector,
        ExtractValue,
        InsertValue,
        Freeze
    };

    enum class PrimitiveType : uint8_t
    {
        Void,
        Label,
        Metadata,
        Token,
        X86AMX,
        WasmExnRef,
        Half,
        BFloat,
        Float,
        Double,
        X86FP80,
        FP128,
        PPCFP128,
        Pointer,
        Integer
    };

    enum class Keyword : uint16_t
    {
        // Boolean / declarations
        True, False, Declare, Define, Global, Constant,

        // Linkage / visibility
        DsoLocal, DsoPreemptable,
        Private, Internal, AvailableExternally,
        Linkonce, LinkonceOdr, Weak, WeakOdr,
        Appending, DLLImport, DLLExport, Common,
        Default, Hidden, Protected,
        UnnamedAddr, LocalUnnamedAddr,
        ExternallyInitialized, ExternWeak, External,
        ThreadLocal, LocalDynamic, InitialExec, LocalExec,

        // Constants
        ZeroInitializer, Undef, Null, None, Poison,

        // Miscellaneous
        To, Caller, Within, From,
        Tail, MustTail, NoTail,
        Target, Triple, SourceFilename,
        Unwind, DataLayout,
        Volatile, Atomic, Unordered, Monotonic,
        Acquire, Release, AcqRel, SeqCst, SyncScope,

        // Fast math
        Nnan, Ninf, Nsz, Arcp, Contract,
        Reassoc, Afn, Fast,

        // Integer flags
        Nuw, Nsw, Nusw, Exact, Disjoint,
        InBounds, Nneg, SameSign, InRange,

        // Module-level
        AddrSpace, Section, Partition, CodeModel,
        Alias, IFunc, Module, Asm, SideEffect,
        IntelDialect, GC, Prefix, Prologue,

        // Sanitizers
        NoSanitizeAddress,
        NoSanitizeHWAddress,
        SanitizeAddressDynInit,

        // Calling conventions
        Ccc, Fastcc, Coldcc, CfGuardCheckcc,
        X86Stdcallcc, X86Fastcallcc,
        X86Thiscallcc, X86Vectorcallcc,
        ArmApcscc, ArmAapcscc, ArmAapcsVfpcc,
        Aarch64VectorPcs, Aarch64SveVectorPcs,
        Aarch64SmePreserveMostFromX0,
        Aarch64SmePreserveMostFromX1,
        Aarch64SmePreserveMostFromX2,
        Msp430Intrcc, AvrIntrcc, AvrSignalcc,
        PtxKernel, PtxDevice,
        SpirKernel, SpirFunc, IntelOclBicc,
        X86_64SysVcc, Win64cc, X86Regcallcc,
        Swiftcc, SwiftTailcc, AnyRegcc,
        PreserveMostcc, PreserveAllcc, PreserveNonecc,
        Ghccc, X86Intrcc, Hhvmcc, HhvmCcc,
        CxxFastTlscc,
        AmdgpuVs, AmdgpuLs, AmdgpuHs,
        AmdgpuEs, AmdgpuGs, AmdgpuPs,
        AmdgpuCs, AmdgpuCsChain,
        AmdgpuCsChainPreserve, AmdgpuKernel,
        AmdgpuGfx, AmdgpuGfxWholeWave,
        Tailcc, M68kRtdcc, Graalcc,
        RiscvVectorCc, RiscvVlsCc,
        CheriotCompartmentCallcc,
        CheriotCompartmentCalleecc,
        CheriotLibraryCallcc,
        Cc, C,

        // Attribute-list framing
        Attributes, Sync, Async,

        // Function / parameter attributes
        Align, AlignStack, Allocalign, Allockind,
        AllocPtr, AllocSize, AlwaysInline,
        Builtin, ByRef, ByVal, Captures, Cold,
        Convergent, CoroElideSafe,
        CoroOnlyDestroyWhenComplete,
        DeadOnReturn, DeadOnUnwind,
        Dereferenceable, DereferenceableOrNull,
        DisableSanitizerInstrumentation,
        ElementType, FnRetThunkExtern, Hot,
        HybridPatchable, ImmArg, InAlloca,
        Initializes, InlineHint, InReg, JumpTable,
        Memory, MinSize, MustProgress, Naked, Nest,
        NoAlias, NoBuiltin, NoCallback, NoCfCheck,
        NoCreateUndefOrPoison, NoDivergenceSource,
        NoDuplicate, NoExt, NoFpClass, NoFree,
        NoImplicitFloat, NoInline, NoMerge,
        NonLazyBind, NonNull, NoProfile, NoRecurse,
        NoRedZone, NoReturn, NoSanitizeBounds,
        NoSanitizeCoverage, NoSync, NoUndef, NoUnwind,
        NullPointerIsValid, OptDebug, OptForFuzzing,
        OptNone, OptSize, Preallocated,
        PreSplitCoroutine, Range, ReadNone, ReadOnly,
        Returned, ReturnsTwice, SafeStack,
        SanitizeAddress, SanitizeAllocToken,
        SanitizeHWAddress, SanitizeMemory,
        SanitizeMemTag, SanitizeNumericalStability,
        SanitizeRealtime, SanitizeRealtimeBlocking,
        SanitizeThread, SanitizeType,
        ShadowCallStack, SignExt, SkipProfile,
        Speculatable, SpeculativeLoadHardening,
        SRet, SSP, SSPReq, SSPStrong, StrictFP,
        SwiftAsync, SwiftError, SwiftSelf,
        UWTable, VScaleRange, WillReturn,
        Writable, WriteOnly, ZeroExt,

        // Memory effects
        Read, Write, ReadWrite, ArgMem,
        TargetMem0, TargetMem1, InaccessibleMem,
        ErrNoMem, ArgMemOnly, InaccessibleMemOnly,
        InaccessibleMemOrArgMemOnly, NoCapture,

        // Capture components
        Address, AddressIsNull, Provenance,
        ReadProvenance,

        // NoFPClass components
        All, Nan, Snan, Qnan, Inf, Pinf,
        Norm, Nnorm, Pnorm, Nsub, Psub,
        Zero, Nzero, Pzero,

        // Types / comdat
        Type, Opaque, Comdat,
        Any, ExactMatch, Largest,
        NoDeduplicate, SameSize,

        // Comparison predicates
        Eq, Ne,
        Slt, Sgt, Sle, Sge,
        Ult, Ugt, Ule, Uge,
        Oeq, One, Olt, Ogt, Ole, Oge,
        Ord, Uno, Ueq, Une,

        // Atomic RMW operations
        Xchg, Nand, Max, Min, Umax, Umin,
        Fmax, Fmin, Fmaximum, Fminimum,
        UincWrap, UdecWrap, UsubCond, UsubSat,

        // Constant expressions
        Splat, VScale, X,
        BlockAddress, DsoLocalEquivalent,
        NoCfi, Ptrauth,

        // Metadata / use lists
        Distinct, UseListOrder, UseListOrderBB,

        // Exception handling
        Personality, Cleanup, Catch, Filter,

        // Summary index tokens
        Path, Hash, Gv, Guid, Name,
        Summaries, Flags, BlockCount,
        Linkage, Visibility, NotEligibleToImport,
        Live, DsoLocal_, CanAutoHide,
        ImportType, Definition, Declaration,
        Function, Insts, FuncFlags,
        ReadNoneSummary, ReadOnlySummary,
        NoRecurseSummary, ReturnDoesNotAlias,
        NoInlineSummary, AlwaysInlineSummary,
        NoUnwindSummary, MayThrow, HasUnknownCall,
        MustBeUnreachable, Calls, Callee,
        Params, Param, Hotness, Unknown,
        Critical, RelBF, Variable, VTableFuncs,
        VirtFunc, Aliasee, Refs, TypeIdInfo,
        TypeTests, TypeTestAssumeVCalls,
        TypeCheckedLoadVCalls,
        TypeTestAssumeConstVCalls,
        TypeCheckedLoadConstVCalls,
        VFuncId, Offset, Args, TypeId,
        TypeIdCompatibleVTable, Summary,
        TypeTestRes, Kind, Unsat, ByteArray,
        Inline, Single, AllOnes, SizeM1BitWidth,
        AlignLog2, SizeM1, BitMask, InlineBits,
        VCallVisibility, WpdResolutions, WpdRes,
        Indir, SingleImpl, BranchFunnel,
        SingleImplName, ResByArg, ByArg,
        UniformRetVal, UniqueRetVal, VirtualConstProp,
        Info, Byte, Bit, VarFlags, CallSites,
        Clones, StackIds, Allocs, Versions,
        MemProf, NotCold
    };
}
