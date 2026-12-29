#pragma once 
#include <cstdint>

namespace llvm
{
   
enum class Linkage : std::uint8_t
{
    Unspecified,
    External,
    AvailableExternally,
    LinkOnce,
    LinkOnceODR,
    Weak,
    WeakODR,
    Appending,
    Internal,
    Private,
    ExternalWeak,
    Common
};

enum class PreemptionSpecifier : std::uint8_t
{
    Unspecified,
    DSOPreemptable,
    DSOLocal
};

enum class Visibility : std::uint8_t
{
    Unspecified,
    Default,
    Hidden,
    Protected
};

enum class DLLStorageClass : std::uint8_t
{
    Unspecified,
    Default,
    DLLImport,
    DLLExport
};

enum class CallingConvention : std::uint8_t
{
    Unspecified,
    C,                  // ccc
    Fast,               // fastcc
    Cold,               // coldcc
    GHC,                // ghccc
    HiPE,               // hipecc
    WebKitJS,           // webkit_jscc
    AnyReg,             // anyregcc
    PreserveMost,       // preserve_mostcc
    PreserveAll,        // preserve_allcc
    PreserveNone,       // preserve_nonecc
    CXXFastTLS,         // cxx_fast_tlscc
    Tail,               // tailcc
    CFGuardCheck,       // cfguard_checkcc
    Swift,              // swiftcc
    SwiftTail,          // swifttailcc

    X86StdCall,         // x86_stdcallcc
    X86FastCall,        // x86_fastcallcc
    X86ThisCall,        // x86_thiscallcc
    X86VectorCall,      // x86_vectorcallcc
    X86RegCall,         // x86_regcallcc
    X86_INTR,           // x86_intrcc
    X86_64SysV,         // x86_64_sysvcc
    Win64,              // win64cc
    X86_64Win64,        // x86_64_win64cc
    X86_64VectorCall,   // x86_64_vectorcallcc

    ARMAPCS,            // arm_apcscc
    ARM_AAPCS,          // arm_aapcscc
    ARM_AAPCSVFP,       // arm_aapcs_vfpcc
    AArch64VectorCall,  // aarch64_vector_pcs
    AArch64SVEVectorCall,// aarch64_sve_vector_pcs

    MSP430INTR,         // msp430_intrcc
    AVRINTR,            // avr_intrcc
    AVRSignal,          // avr_signalcc

    PTXKernel,          // ptx_kernel
    PTXDevice,          // ptx_device

    SPIRFunc,           // spir_func
    SPIRKernel,         // spir_kernel
    IntelOCLBICC,       // intel_ocl_bicc

    AMDGPUVS,           // amdgpu_vs
    AMDGPUGS,           // amdgpu_gs
    AMDGPUPS,           // amdgpu_ps
    AMDGPUCS,           // amdgpu_cs
    AMDGPULS,           // amdgpu_ls
    AMDGPUHS,           // amdgpu_hs
    AMDGPUES,           // amdgpu_es
    AMDGPUKernel,       // amdgpu_kernel
    AMDGPUGfx,          // amdgpu_gfx

    M68k_INTR,          // m68k_intrcc
    RISCVVectorCall,    // riscv_vector_cc

    Invalid
};

enum class ReturnAttribute : std::uint8_t
{   
    Unspecified,
    SignExt,
    ZeroExt,
    InReg,
    NoAlias,
    NonNull,
    NoUndef,
    Dereferenceable,
    DereferenceableOrNull
};

enum class TypeSpec
{
    Unspecified,
    Void,
    Integer,
    Float,
    Struct
};

enum class Preemption : std::uint8_t
{
    Unspecified,
    DSOPreemptable,
    DSOLocal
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

struct Type
{
    size_t bitSize;
    uint32_t alignment;
    llvm::TypeSpec type;
};

}
