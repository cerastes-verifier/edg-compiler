//type:fn
//options_all:--c++20 --gnu_version=150000
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:(line 18: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 22: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 26: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 30: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// The attribute that has to be on the first declaration of a function (see
// GH-first-decl) in GNU C++ mode, where friend declarations that are not
// definitions can have standard attributes, and where the front end
// predeclares builtin functions.
#if TEST_NUMBER == 1
// A friend declaration of a function declared before.
struct S;
void g(S);
struct S { [[edg::r_first]] friend void g(S); };
#elif TEST_NUMBER == 2
// A friend declaration of a member function of another class.
struct S { void m(); };
struct T { [[edg::r_first]] friend void S::m(); };
#elif TEST_NUMBER == 3
// A builtin function that was used before it is declared.
void g() { __builtin_abs(1); }
extern "C" [[edg::r_first]] int __builtin_abs(int);
#elif TEST_NUMBER == 4
// A builtin function that was not used: the predeclaration is the first
// declaration.
extern "C" [[edg::r_first]] unsigned __builtin_bswap32(unsigned);
#endif /* TEST_NUMBER */
