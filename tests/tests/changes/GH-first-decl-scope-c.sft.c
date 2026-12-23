//type:fn
//options:--c23 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --gnu_version=150000:--c17 --gnu_version=150000:--c23 --clang_version=210108:--c23 --clang_version=210108:--c23 --clang_version=210108:--c17 --gnu_version=150000
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:(line 15: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 19: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 24: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 30: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// More paths to a redeclaration that adds the attribute of GH-first-decl, in C.
#define CASE ((TEST_NUMBER - 1) % 4 + 1)
#if CASE == 1
// Two block-scope declarations and none at file scope.
int g(void) { extern int f(void); return f(); }
int h(void) { [[edg::r_first]] extern int f(void); return f(); }
#elif CASE == 2
// Declared at file scope, then at block scope where a local hides it.
int f(void) { return 1; }
int g(void) { int f = 0; { [[edg::r_first]] extern int f(void); } return f; }
#elif CASE == 3
// An inline function.
static inline int f(void) { return 1; }
int g(void) { return f(); }
[[edg::r_first]] int f(void);
#elif CASE == 4
// An inline definition that only serves for inlining (gnu_inline), replaced
// by a definition that has the attribute.
extern inline __attribute__((gnu_inline)) int f(void) { return 1; }
int g(void) { return f(); }
[[edg::r_first]] int f(void) { return 2; }
#endif /* TEST_NUMBER */
