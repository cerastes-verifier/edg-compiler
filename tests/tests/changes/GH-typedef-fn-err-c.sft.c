//type:fn
//options_all:--c17 --gnu_version=150000
//remark:[GH #?] Where a registered attribute cannot describe the function type of a typedef in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:(line 13: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 16: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 20: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 23: error: identifier-list\s+parameters\s+may\s+only\s+be\s+used\s+in\s+a\s+function\s+definition)
// 12/21/26  [GH #?]
//
// In C before C23 a typedef whose function type has no prototype cannot have
// the attribute.

#if TEST_NUMBER == 1
typedef int F1() [[edg::r_tpre(1)]];
#elif TEST_NUMBER == 2
// A pointer to function.
typedef int (*pf2)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 3
// A typedef in a function body.
void f3(void) {
  typedef int F3(int x) [[edg::r_tpre(x > 0)]];
}
#elif TEST_NUMBER == 4
typedef int F4(a) [[edg::r_tpre(1)]];
#endif
