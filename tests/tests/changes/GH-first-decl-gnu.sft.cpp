//type:fn
//options_all:--c++20 --gnu_version=150000
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:(line 18: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 23: error: attribute\s+"edg::r_first_noconst"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 28: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 32: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 36: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 40: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// The attribute that has to be on the first declaration of a function (see
// GH-first-decl) in GNU C++ mode, where friend declarations that are not
// definitions can have standard attributes, and where the front end
// predeclares builtin functions.
#if TEST_NUMBER == 1
// A function with C language linkage declared again in another namespace:
// GNU mode has a routine for each, and they are one function.
namespace N1 { extern "C" void e(); }
namespace N2 { extern "C" [[edg::r_first]] void e(); }
#elif TEST_NUMBER == 2
// The same, with constant evaluation in between.
namespace N1 { extern "C" constexpr int e() { return 1; } }
static_assert(N1::e() == 1, "");
namespace N2 { extern "C" [[edg::r_first_noconst]] constexpr int e(); }
#elif TEST_NUMBER == 3
// A friend declaration of a function declared before.
struct S;
void g(S);
struct S { [[edg::r_first]] friend void g(S); };
#elif TEST_NUMBER == 4
// A friend declaration of a member function of another class.
struct S { void m(); };
struct T { [[edg::r_first]] friend void S::m(); };
#elif TEST_NUMBER == 5
// A builtin function that was used before it is declared.
void g() { __builtin_abs(1); }
extern "C" [[edg::r_first]] int __builtin_abs(int);
#elif TEST_NUMBER == 6
// A builtin function that was not used: the predeclaration is the first
// declaration.
extern "C" [[edg::r_first]] unsigned __builtin_bswap32(unsigned);
#endif /* TEST_NUMBER */
