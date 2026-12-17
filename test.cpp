#include "pch.h"
#include <cstdlib>
#include <string>
#include <vector>
#include <climits>
#include <chrono>
#include <ctime>

#ifndef COD_CORECTAT
#define COD_CORECTAT 1
#endif

using sint32 = int;

constexpr sint32 A_NEGATIV = -1;
constexpr sint32 N_INVALID = -3;
constexpr sint32 P_NULL = -4;
constexpr sint32 N_MAXIM = 60000;

void logMessage(const char* msg);
sint32 analyze(const sint32* p, sint32 n);

static sint32 compute(sint32 a, sint32 b)
{
    return a < 0 ? A_NEGATIV : a + b;
}

static sint32 process(const sint32*, sint32 nr)
{
    sint32 sum = 0;
    for (sint32 i = 0; i < nr; ++i)
    {
        sum += i;
    }
    return compute(sum, nr);
}

sint32 analyze(const sint32* p, sint32 n)
{
    logMessage("start");

#if COD_CORECTAT == 0
    if (n == 0)
    {
        p = nullptr;
    }
#endif

    sint32 result;
    if (n < 0 || n > N_MAXIM)
    {
        result = N_INVALID;
    }
#if COD_CORECTAT == 1
    else if (n == 0 || (p != nullptr && *p <= 0))
#else
    else if (*p <= 0 || n == 0)
#endif
    {
        result = 0;
    }
    else if (p == nullptr)
    {
        result = P_NULL;
    }
    else
    {
        result = process(p, n);
    }

    const std::string resultText = std::to_string(result);
    logMessage(resultText.c_str());
    return result;
}

static std::vector<std::string> g_log;
void logMessage(const char* msg) { g_log.emplace_back(msg ? msg : "<null>"); }

class Cod32 : public ::testing::Test {
protected:
    void SetUp() override { g_log.clear(); }
};

#define REQ(ids) RecordProperty("requirement", ids)


//  analyze  (black-box: clase de echivalenta + boundary)


// ---- R1: *p <= 0 -> 0 ----
TEST_F(Cod32, T01_R1_PrimulElementZero) {
    REQ("R1");
    sint32 a[2] = { 0, 5 };
    EXPECT_EQ(0, analyze(a, 2));
}
TEST_F(Cod32, T02_R1_PrimulElementNegativ) {
    REQ("R1");
    sint32 a[1] = { -3 };
    EXPECT_EQ(0, analyze(a, 1));
}

// ---- R2, R3, R6: *p > 0 -> process -> compute ----
TEST_F(Cod32, T03_R2_Boundary_PrimulElementUnu) {
    REQ("R2,R3,R4,R6");
    sint32 a[1] = { 1 };
    EXPECT_EQ(1, analyze(a, 1));          // s=0, compute(0,1)=1
}
TEST_F(Cod32, T04_R2_R3_R6_CazTipic) {
    REQ("R2,R3,R4,R6");
    sint32 a[4] = { 5, 9, 9, 9 };
    EXPECT_EQ(10, analyze(a, 4));         // s=0+1+2+3=6, 6+4=10
}

// ---- R7: n intre 0 si 1000 ----
TEST_F(Cod32, T05_R7_N_Zero) {
    REQ("R7,R14");
    sint32 a[1] = { 7 };
    EXPECT_EQ(0, analyze(a, 0));
}
TEST_F(Cod32, T06_R7_N_1000) {
    REQ("R7");
    std::vector<sint32> v(1000, 1);
    EXPECT_EQ(500500, analyze(v.data(), 1000));   // 499500 + 1000
}

// ---- Limite reale N_MAXIM ----
TEST_F(Cod32, T07_N_Maxim_60000_FaraDepasire) {
    REQ("R7");
    std::vector<sint32> v(60000, 1);
    EXPECT_EQ(1800030000, analyze(v.data(), 60000));
}
TEST_F(Cod32, T08_N_60001_Invalid) {
    REQ("R7");
    sint32 a[1] = { 1 };
    EXPECT_EQ(-3, analyze(a, 60001));
}
TEST_F(Cod32, T09_N_Negativ) {
    REQ("R7");
    sint32 a[1] = { 1 };
    EXPECT_EQ(-3, analyze(a, -1));
}
TEST_F(Cod32, T10_N_IntMin) {
    REQ("R7");
    sint32 a[1] = { 1 };
    EXPECT_EQ(-3, analyze(a, INT_MIN));
}

// ---- R13: pointer nul tratat fara eroare ----
TEST_F(Cod32, T11_R13_PNull_NPozitiv) {
    REQ("R13");
    EXPECT_EQ(-4, analyze(nullptr, 5));
}
TEST_F(Cod32, T12_R13_PNull_NZero_NuEEroare) {
    REQ("R13,R7");
    EXPECT_EQ(0, analyze(nullptr, 0));
}
TEST_F(Cod32, T13_R13_PNull_NNegativ_PrioritateN) {
    REQ("R13,R7");
    EXPECT_EQ(-3, analyze(nullptr, -1));
}

// ---- R9: determinism ----
TEST_F(Cod32, T14_R9_Determinism) {
    REQ("R9");
    sint32 a[4] = { 5, 9, 9, 9 };
    sint32 r1 = analyze(a, 4);
    sint32 r2 = analyze(a, 4);
    sint32 r3 = analyze(a, 4);
    EXPECT_EQ(r1, r2);
    EXPECT_EQ(r2, r3);
}

// ---- R10: logMessage la fiecare apel, pe toate ramurile ----
TEST_F(Cod32, T15_R10_LogLaFiecareApel_ToateRamurile) {
    REQ("R10");
    sint32 a[2] = { 1, 1 };
    sint32 z[1] = { 0 };
    const struct { const sint32* p; sint32 n; } cazuri[] = {
        { a, -1 },{ a, 60001 },{ a, 0 },{ nullptr, 3 },{ a, 2 },{ z, 1 }
    };
    for (const auto& c : cazuri) {
        g_log.clear();
        analyze(c.p, c.n);
        ASSERT_FALSE(g_log.empty());
        EXPECT_EQ("start", g_log.front());
    }
}
TEST_F(Cod32, T16_R10_TreiApeluri_TreiMesajeStart) {
    REQ("R10");
    sint32 a[1] = { 1 };
    analyze(a, 1); analyze(a, 1); analyze(a, 1);
    int start = 0;
    for (const auto& m : g_log) if (m == "start") ++start;
    EXPECT_EQ(3, start);
}

// ---- R15: logMessage cu rezultatul ca sir ----
TEST_F(Cod32, T17_R15_RezultatulCaSir) {
    REQ("R15");
    sint32 a[4] = { 5, 9, 9, 9 };
    EXPECT_EQ(10, analyze(a, 4));
    ASSERT_EQ(2u, g_log.size());
    EXPECT_EQ("10", g_log.back());
}
TEST_F(Cod32, T18_R15_DouaMesaje_StartSiRezultat) {
    REQ("R15");
    sint32 a[4] = { 5, 9, 9, 9 };
    analyze(a, 4);
    ASSERT_EQ(2u, g_log.size());
    EXPECT_EQ("start", g_log[0]);
    EXPECT_EQ("10", g_log[1]);
}
TEST_F(Cod32, T18b_R15_LogheazaZeroSiEroare) {
    REQ("R15");
    sint32 zero[1] = { 0 };
    EXPECT_EQ(0, analyze(zero, 1));
    ASSERT_EQ("0", g_log.back());

    g_log.clear();
    sint32 a[1] = { 1 };
    EXPECT_EQ(N_INVALID, analyze(a, -1));
    ASSERT_EQ("-3", g_log.back());
}

// ---- R11: sub 1 ms per call pentru n=1000 ----
TEST_F(Cod32, Analyze_RaspundeRapid)
{
    REQ("R11");
    std::vector<sint32> v(1000, 1);

    const clock_t start = clock();
    for (int i = 0; i < 1000; ++i)
    {
        analyze(v.data(), 1000);
    }

    const double microsecondsPerCall =
        static_cast<double>(clock() - start) / CLOCKS_PER_SEC * 1000000 / 1000;

    EXPECT_LT(microsecondsPerCall, 1000.0);
}


//  process  (driver direct, white-box)

TEST_F(Cod32, P01_R3_R6_SumaValorilorTabloului) {
    REQ("R3,R6");
    sint32 d[4] = { 1, 1, 1, 1 };
    EXPECT_EQ(8, process(d, 4));
}
TEST_F(Cod32, P02_R3_ValorileTablouluiInfluenteazaRezultatul) {
    REQ("R3");
    sint32 d1[4] = { 1, 1, 1, 1 };
    sint32 d2[4] = { 5, 6, 7, 8 };
    EXPECT_NE(process(d1, 4), process(d2, 4));
}
TEST_F(Cod32, P03_R8_PointerNul) {
    REQ("R8");
    EXPECT_EQ(15, process(nullptr, 5));           // 10 + 5
}
TEST_F(Cod32, P04_BucloFaraIteratii_NrZero) {
    REQ("R3,R14");
    EXPECT_EQ(0, process(nullptr, 0));            // s=0, compute(0,0)=0
}
TEST_F(Cod32, P05_UnaSingura_Iteratie) {
    REQ("R3");
    sint32 d[1] = { 1 };
    EXPECT_EQ(1, process(d, 1));
}


//  compute  (driver direct, white-box)
TEST_F(Cod32, C01_R4_APozitiv) { REQ("R4"); EXPECT_EQ(7, compute(3, 4)); }
TEST_F(Cod32, C02_R4_Boundary_AZero) { REQ("R4"); EXPECT_EQ(4, compute(0, 4)); }
TEST_F(Cod32, C03_R5_ANegativ) { REQ("R5"); EXPECT_EQ(-1, compute(-1, 4)); }
TEST_F(Cod32, C04_R5_Boundary_AMin) { REQ("R5"); EXPECT_EQ(-1, compute(INT_MIN, 4)); }
TEST_F(Cod32, C05_R14_BZero_FaraCrash) { REQ("R14"); EXPECT_EQ(0, compute(0, 0)); }
TEST_F(Cod32, C06_R4_APozitiv_BZero) { REQ("R4,R14"); EXPECT_EQ(5, compute(5, 0)); }
TEST_F(Cod32, C07_R5_ANegativ_BZero) { REQ("R5,R14"); EXPECT_EQ(-1, compute(-1, 0)); }

// R12 (mentenabilitate) se verifica prin revizuire de cod, nu printr-un test runtime.

static void cazPointerValidNZero()
{
    sint32 value = 5;
    std::exit(analyze(&value, 0) == 0 ? 0 : 1);
}

static void cazPointerNulNPozitiv()
{
    std::exit(analyze(nullptr, 5) == P_NULL ? 0 : 1);
}

TEST(PointerNulDeathTest, PointerValidNZeroNuSeOpresc)
{
    REQ("R7,R13");
    EXPECT_EXIT(cazPointerValidNZero(), ::testing::ExitedWithCode(0), "");
}

TEST(PointerNulDeathTest, PointerNulNPozitivReturneazaEroare)
{
    REQ("R13");
    EXPECT_EXIT(cazPointerNulNPozitiv(), ::testing::ExitedWithCode(0), "");
}