//type:fn
//options:--c17 --gnu_version=150000:--c17 --gnu_version=150000:--c17 --gnu_version=150000:--c17 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --gnu_version=150000:--c17 --clang_version=210108:--c17 --clang_version=210108:--c17 --clang_version=210108:--c17 --clang_version=210108:--c23 --clang_version=210108:--c23 --clang_version=210108:--c17 --clang_version=210108:--c23 --clang_version=210108
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:16
//match_regex:(line 18: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 22: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 26: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 30: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// The attribute that has to be on the first declaration of a function (see
// GH-first-decl) in C: a call that declares the function implicitly, a
// function that the front end predeclares, old-style definitions, and
// block-scope declarations come before the attribute.  (Case 15 is C17.)
#define CASE ((TEST_NUMBER - 1) % 4 + 1)
#if CASE == 1
// A function declared implicitly by a call.
void g(void) { f(); }
[[edg::r_first]] int f(void);
#elif CASE == 2
// The definition after the implicit declaration.
void g(void) { f(); }
[[edg::r_first]] void f(void) {}
#elif CASE == 3
// An old-style definition after a prototype.
int k(int a);
[[edg::r_first]] int k(a) int a; { return a; }
#elif CASE == 4
// A block-scope declaration before the file-scope one.
void h(void) { void k(void); k(); }
[[edg::r_first]] void k(void);
#endif /* TEST_NUMBER */
