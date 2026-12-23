//type:fn
//options_all:--c++20
//remark:[GH #?] Every declarator of a declaration gets the registered attributes written before the declaration
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:(line 21: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match|line 26: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match|line 31: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match|line 36: error: attribute\s+"edg::r_pre2"\s+does\s+not\s+match|line 42: error: attribute\s+"edg::r_post"\s+does\s+not\s+match|line 47: error: attribute\s+"edg::r_pre"\s+does\s+not\s+match)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// Registered attributes written before a declaration with several declarators
// appertain to each of them.  Attaching them to one declarator used to change
// the list the later ones got: a RAF_MUST_MATCH attribute (edg::r_pre) that a
// declarator's function already had was taken off the list, so the later
// declarators lost it without a diagnostic.  Every case shows that a later
// declarator has the attribute, by a later declaration that does not match it.
// GH-decl-list-attrs-ok shows the accepted forms.
#if TEST_NUMBER == 1
// The first declarator's function already has the attribute.
[[edg::r_pre(1)]] void aa(void);
[[edg::r_pre(1)]] void aa(void), bb(void);
[[edg::r_pre(0)]] void bb(void);
#elif TEST_NUMBER == 2
// A declarator in the middle has it already: the one after it keeps it.
[[edg::r_pre(1)]] void bb(void);
[[edg::r_pre(1)]] void aa(void), bb(void), cc(void);
[[edg::r_pre(0)]] void cc(void);
#elif TEST_NUMBER == 3
// The last declarator has it already: the ones before it keep it.
[[edg::r_pre(1)]] void cc(void);
[[edg::r_pre(1)]] void aa(void), bb(void), cc(void);
[[edg::r_pre(0)]] void bb(void);
#elif TEST_NUMBER == 4
// A list of two attributes that must match, the first declarator declared.
[[edg::r_pre(1), edg::r_pre2(1)]] void aa(void);
[[edg::r_pre(1), edg::r_pre2(1)]] void aa(void), bb(void);
[[edg::r_pre(1), edg::r_pre2(0)]] void bb(void);
#elif TEST_NUMBER == 5
// The attributes of a later declarator that are written after its parameter
// list are kept together with the ones written before the declaration.
void aa(void) [[edg::r_pre(1)]];
[[edg::r_pre(1)]] void aa(void), bb(void) [[edg::r_post(1)]];
void bb(void) [[edg::r_post(1)]];
#elif TEST_NUMBER == 6
// A block-scope declaration.
[[edg::r_pre(1)]] void aa(void);
void h(void) { [[edg::r_pre(1)]] void aa(void), bb(void); }
[[edg::r_pre(0)]] void bb(void);
#endif /* TEST_NUMBER */
