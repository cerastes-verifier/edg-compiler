//type:fp
//options:--c17 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --clang_version=210108
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The second routines of GH-first-decl-unmatched that are accepted: attributes
// without the flag.
#define CASE 1
#if CASE == 1
// An attribute without the flag stays accepted on the second routine.
void g(void) { __builtin_abs(-1); }
[[edg::r_fn]] long __builtin_abs(long);
#endif /* TEST_NUMBER */
