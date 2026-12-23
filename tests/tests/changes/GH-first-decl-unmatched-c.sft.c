//type:fn
//options:--c17 --gnu_version=150000:--c17 --gnu_version=150000:--c17 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --clang_version=210108:--c23 --clang_version=210108:--c23 --clang_version=210108
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:9
//match_regex:(line 18: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 21: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 26: error: attribute\s+"edg::r_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// A declaration that does not match an earlier declaration of the function, in
// the modes in which that is only a warning and the front end makes a second
// routine, is not the first declaration (see GH-first-decl).
#define CASE ((TEST_NUMBER - 1) % 3 + 1)
#if CASE == 1
// A builtin function that was used is declared again with another type: the
// front end only warns, and makes a second routine.
void g(void) { __builtin_abs(-1); }
[[edg::r_first]] long __builtin_abs(long);
#elif CASE == 2
// The same for a builtin function that was not used.
[[edg::r_first]] long __builtin_abs(long);
#elif CASE == 3
// A later declaration of the second routine.
void g(void) { __builtin_abs(-1); }
long __builtin_abs(long);
[[edg::r_first]] long __builtin_abs(long);
#endif /* TEST_NUMBER */
