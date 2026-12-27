#include <iostream>


#include <iostream>
#include <intrin.h>
#include <cstring>
#include <tchar.h>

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


unsigned SIMDSupport()
{
    bool AVX512 = false;
    bool AVX = false;
    bool SSE = false;
    bool b;

    unsigned maska = 0;

    unsigned max_fun = MaxFun(0);

    // Перевірка можливості використання XSAVE та OSXSAVE
    if (max_fun >= 1)
    {
        b = check_properties(1, 2, 26) &&
            check_properties(1, 2, 27);

        if (b)
        {
            // Отримання значення регістра XCR0
            unsigned long long res = _xgetbv(0);

            unsigned long long flags1 = 7ULL + (7ULL << 5);
            unsigned long long flags2 = 7ULL;
            unsigned long long flags3 = 3ULL;

            AVX512 = (res & flags1) == flags1;
            AVX = (res & flags2) == flags2;
            SSE = (res & flags3) == flags3;

            // Перевірка AVX-512
            if (max_fun >= 7 && AVX512)
            {
                b = check_properties(7, 1, 16);

                if (b)
                    maska |= (1u << AVX512SUPPORT);
            }

            // Перевірка AVX та AVX2
            if (AVX)
            {
                if (max_fun >= 7)
                {
                    b = check_properties(7, 1, 5);

                    if (b)
                        maska |= (1u << AVX2SUPPORT);
                }

                b = check_properties(1, 2, 28);

                if (b)
                    maska |= (1u << AVXSUPPORT);
            }

            // Перевірка SSE та його розширень
            if (SSE)
            {
                b = check_properties(1, 2, 20);
                if (b)
                    maska |= (1u << SSE42SUPPORT);

                b = check_properties(1, 2, 19);
                if (b)
                    maska |= (1u << SSE41SUPPORT);

                b = check_properties(1, 2, 9);
                if (b)
                    maska |= (1u << SSSE3SUPPORT);

                b = check_properties(1, 2, 0);
                if (b)
                    maska |= (1u << SSE3SUPPORT);

                b = check_properties(1, 3, 26);
                if (b)
                    maska |= (1u << SSE2SUPPORT);

                b = check_properties(1, 3, 25);
                if (b)
                    maska |= (1u << SSESUPPORT);
            }
        }
    }

    return maska;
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

    if (maska & (1u << SSESUPPORT))
        cout << "SSE: SUPPORTED" << endl;

    if (maska & (1u << SSE2SUPPORT))
        cout << "SSE2: SUPPORTED" << endl;

    if (maska & (1u << SSE3SUPPORT))
        cout << "SSE3: SUPPORTED" << endl;

    if (maska & (1u << SSSE3SUPPORT))
        cout << "SSSE3: SUPPORTED" << endl;

    if (maska & (1u << SSE41SUPPORT))
        cout << "SSE4.1: SUPPORTED" << endl;

    if (maska & (1u << SSE42SUPPORT))
        cout << "SSE4.2: SUPPORTED" << endl;

    if (maska & (1u << AVXSUPPORT))
        cout << "AVX: SUPPORTED" << endl;

    if (maska & (1u << AVX2SUPPORT))
        cout << "AVX2: SUPPORTED" << endl;

    if (maska & (1u << AVX512SUPPORT))
        cout << "AVX-512: SUPPORTED" << endl;


    cout << endl;
    cout << "SIMD mask: " << maska << endl;

    return 0;
}
