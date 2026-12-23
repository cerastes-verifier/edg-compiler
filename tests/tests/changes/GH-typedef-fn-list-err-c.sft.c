//type:fn
//options_all:--c23
//remark:[GH #?] A list of typedef declarators with an attribute of a function type in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:(line 14: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 17: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 20: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 23: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 26: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 29: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here)
// 12/23/26  [GH #?]
//
// An attribute of a typedef's function type needs a declaration with one
// declarator: with a list it is an error wherever it is written.

#if TEST_NUMBER == 1
// In front of the declaration.
[[edg::r_tpre(true)]] typedef int f1(int), g1(int);
#elif TEST_NUMBER == 2
// Behind the first declarator.
typedef int f2(int x) [[edg::r_tpre(x > 0)]], g2(int);
#elif TEST_NUMBER == 3
// Behind the second declarator.
typedef int f3(int), g3(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 4
// Behind each of them.
typedef int f4(int x) [[edg::r_tpre(x > 0)]], g4(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 5
// After the name of the first.
typedef int f5 [[edg::r_tpre(true)]] (int), g5(int);
#elif TEST_NUMBER == 6
// Behind a function after a pointer.
typedef int *p6, g6(int x) [[edg::r_tpre(x > 0)]];
#endif
