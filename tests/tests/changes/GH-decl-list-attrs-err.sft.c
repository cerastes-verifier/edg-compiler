//type:fn
//options_all:--c23
//remark:[GH #?] Every declarator of a declaration gets the registered attributes written before the declaration
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:(line 17: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match|line 22: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match)
//match_regex:(line 18: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match|line 23: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match)[\s\S]*^2 errors detected
// 12/23/26  [GH #?]
//
// A declarator whose function already has other attributes that must match
// gets the one error, and the other declarators of the declaration still get
// the attribute (shown by a later declaration of one of them that does not
// match it).  See GH-decl-list-attrs.
#if TEST_NUMBER == 1
// The first declarator is in error.
[[edg::r_pre(0)]] void aa(void);
[[edg::r_pre(1)]] void aa(void), bb(void);
[[edg::r_pre(0)]] void bb(void);
#elif TEST_NUMBER == 2
// A declarator in the middle is in error.
[[edg::r_pre(0)]] void bb(void);
[[edg::r_pre(1)]] void aa(void), bb(void), cc(void);
[[edg::r_pre(0)]] void cc(void);
#endif /* TEST_NUMBER */
