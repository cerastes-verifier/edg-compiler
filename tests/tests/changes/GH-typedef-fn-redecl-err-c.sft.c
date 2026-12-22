//type:fn
//options_all:--c23
//remark:[GH #?] A typedef of a function type declared again with other attributes in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:(line 14: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 17: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration)
// 12/21/26  [GH #?]
//
// In C too a later declaration of a typedef cannot have other attributes of
// the function type.

#if TEST_NUMBER == 1
typedef bool P1(int x) [[edg::r_tpre(x > 0)]];
typedef bool P1(int x) [[edg::r_tpre(x > 1)]];
#elif TEST_NUMBER == 2
typedef bool P2(int x);
typedef bool P2(int x) [[edg::r_tpre(x > 0)]];
#endif
