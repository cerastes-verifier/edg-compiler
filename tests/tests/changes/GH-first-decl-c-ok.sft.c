//type:fp
//options:--c17 --gnu_version=150000:--c23 --gnu_version=150000:--c17 --clang_version=210108:--c17 --clang_version=210108
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The accepted uses in C (see GH-first-decl-c).
#define CASE ((TEST_NUMBER - 1) % 1 + 1)
#if CASE == 1
// Prototypes, definitions, old-style definitions and block scope.
[[edg::r_first]] int f(int);
int f(int);
[[edg::r_first]] int f(int a) { return a; }
[[edg::r_first]] int k(a) int a; { return a; }
[[edg::r_first]] int k(int a);
void h(void) { [[edg::r_first]] void m(void); m(); }
[[edg::r_first]] void m(void) {}
[[edg::r_first]] void m2(void);
void h2(void) { void m2(void); m2(); }
[[edg::r_first_noconst]] int n(void);
int n(void) { return 1; }
#endif /* TEST_NUMBER */
