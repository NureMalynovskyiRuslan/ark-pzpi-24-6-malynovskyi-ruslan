#include <iostream>
#include <intrin.h>
#include <cstring>

using namespace std;

// ЗАВДАННЯ 1. Визначення типу процесора

typedef enum {
    INTEL,
    AMD,
    OTHER
} ProcessorType;

ProcessorType DefineProcessorType()
{
    ProcessorType Type = OTHER;

    char INTELName[13] = "GenuineIntel";
    char AMDName[13] = "AuthenticAMD";
    char ProcessorName[13];

    ProcessorName[12] = 0;

    int Regs[4];

    __cpuid(Regs, 0);

    memcpy(ProcessorName, &Regs[1], 4);
    memcpy(ProcessorName + 4, &Regs[3], 4);
    memcpy(ProcessorName + 8, &Regs[2], 4);

    if (memcmp(INTELName, ProcessorName, 12) == 0)
        Type = INTEL;
    else if (memcmp(AMDName, ProcessorName, 12) == 0)
        Type = AMD;

    return Type;
}


// ДОПОМІЖНІ ФУНКЦІЇ ДЛЯ ЗАВДАННЯ 5

// Отримання максимального номера функції CPUID
unsigned MaxFun(unsigned function)
{
    int Regs[4];

    __cpuid(Regs, function);

    return (unsigned)Regs[0];
}

// Перевірка конкретного біта CPUID
bool check_properties(unsigned function,
    unsigned reg,
    unsigned bit)
{
    int Regs[4];

    __cpuid(Regs, function);

    return (((unsigned)Regs[reg] & (1u << bit)) != 0);
}


// ЗАВДАННЯ 5. Визначення SIMD-можливостей

typedef enum {
    SSESUPPORT,
    SSE2SUPPORT,
    SSE3SUPPORT,
    SSSE3SUPPORT,
    SSE41SUPPORT,
    SSE42SUPPORT,
    AVXSUPPORT,
    AVX2SUPPORT,
    AVX512SUPPORT
} SIMDType;

// Номери регістрів у результаті CPUID
enum CpuidRegister { REG_EAX, REG_EBX, REG_ECX, REG_EDX };

// Номери функцій CPUID та службових бітів
const unsigned FEATURES_LEAF = 1;
const unsigned EXTENDED_FEATURES_LEAF = 7;
const unsigned XSAVE_BIT = 26;
const unsigned OSXSAVE_BIT = 27;

// Маски регістра XCR0
const unsigned long long XCR0_SSE_STATE    = 0x03;
const unsigned long long XCR0_AVX_STATE    = 0x07;
const unsigned long long XCR0_AVX512_STATE = 0xE7;

// Опис одного SIMD-розширення
struct SimdFeature {
    SIMDType type;
    const char* name;
    unsigned leaf, reg, bit;
    unsigned long long osState;
};

const SimdFeature SIMD_FEATURES[] = {
    { SSESUPPORT,    "SSE",     FEATURES_LEAF,          REG_EDX, 25, XCR0_SSE_STATE },
    { SSE2SUPPORT,   "SSE2",    FEATURES_LEAF,          REG_EDX, 26, XCR0_SSE_STATE },
    { SSE3SUPPORT,   "SSE3",    FEATURES_LEAF,          REG_ECX,  0, XCR0_SSE_STATE },
    { SSSE3SUPPORT,  "SSSE3",   FEATURES_LEAF,          REG_ECX,  9, XCR0_SSE_STATE },
    { SSE41SUPPORT,  "SSE4.1",  FEATURES_LEAF,          REG_ECX, 19, XCR0_SSE_STATE },
    { SSE42SUPPORT,  "SSE4.2",  FEATURES_LEAF,          REG_ECX, 20, XCR0_SSE_STATE },
    { AVXSUPPORT,    "AVX",     FEATURES_LEAF,          REG_ECX, 28, XCR0_AVX_STATE },
    { AVX2SUPPORT,   "AVX2",    EXTENDED_FEATURES_LEAF, REG_EBX,  5, XCR0_AVX_STATE },
    { AVX512SUPPORT, "AVX-512", EXTENDED_FEATURES_LEAF, REG_EBX, 16, XCR0_AVX512_STATE }
};

unsigned SIMDSupport()
{
    unsigned maxLeaf = MaxFun(0);

    if (maxLeaf < FEATURES_LEAF)
        return 0;

    // Перевірка можливості використання XSAVE та OSXSAVE
    if (!check_properties(FEATURES_LEAF, REG_ECX, XSAVE_BIT) ||
        !check_properties(FEATURES_LEAF, REG_ECX, OSXSAVE_BIT))
        return 0;

    // Отримання значення регістра XCR0
    unsigned long long xcr0 = _xgetbv(0);
    unsigned mask = 0;

    for (const SimdFeature& f : SIMD_FEATURES)
    {
        bool osReady = (xcr0 & f.osState) == f.osState;

        if (osReady && f.leaf <= maxLeaf && check_properties(f.leaf, f.reg, f.bit))
            mask |= 1u << f.type;
    }

    return mask;
}


int main()
{
    setlocale(LC_ALL, "ukr");

    // Завдання 1
    cout << "==================================" << endl;
    cout << "     PROCESSOR TYPE" << endl;
    cout << "==================================" << endl;

    ProcessorType Type = DefineProcessorType();

    switch (Type)
    {
    case INTEL:
        cout << "ProcessorType: INTEL" << endl;
        break;

    case AMD:
        cout << "ProcessorType: AMD" << endl;
        break;

    case OTHER:
        cout << "ProcessorType: OTHER" << endl;
        break;
    }

    // Завдання 5
    cout << endl;
    cout << "==================================" << endl;
    cout << "       SIMD SUPPORT" << endl;
    cout << "==================================" << endl;

    unsigned maska = SIMDSupport();

    for (const SimdFeature& f : SIMD_FEATURES)
        if (maska & (1u << f.type))
            cout << f.name << ": SUPPORTED" << endl;

    cout << endl;
    cout << "SIMD mask: " << maska << endl;

    return 0;
}