//type:fp
//options:--c23:--c23:--c23:--c17 --gnu_version=150000:--c17 --gnu_version=150000:--c17 --gnu_version=150000
//remark:[GH #?] Every declarator of a declaration gets the registered attributes written before the declaration
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The accepted uses of registered attributes before a declaration with several
// declarators (see GH-decl-list-attrs): a later declaration that repeats what
// each declarator was given matches it.
#define CASE ((TEST_NUMBER - 1) % 3 + 1)
#if CASE == 1
// Each declarator has what was written, whichever was declared before.
[[edg::r_pre(1)]] void aa(void);
[[edg::r_pre(1)]] void aa(void), bb(void), cc(void);
[[edg::r_pre(1)]] void bb(void);
[[edg::r_pre(1)]] void cc(void) {}
[[edg::r_pre(1)]] void dd(void);
[[edg::r_pre(1)]] void ee(void), dd(void), ff(void);
[[edg::r_pre(1)]] void ee(void);
[[edg::r_pre(1)]] void ff(void);
#elif CASE == 2
// Attributes written before and after a declarator, in one declaration.
void aa(void) [[edg::r_pre(1)]];
[[edg::r_pre(1)]] void aa(void), bb(void) [[edg::r_post(1)]];
[[edg::r_pre(1)]] void bb(void) [[edg::r_post(1)]];
#elif CASE == 3
// Attributes that accumulate, and a mixed list.
[[edg::r_fn, edg::r_pre(1)]] void aa(void);
[[edg::r_fn, edg::r_pre(1)]] void aa(void), bb(void), cc(void);
[[edg::r_pre(1)]] void cc(void);
[[edg::r_fn]] void d1(void), d2(void);
#endif /* TEST_NUMBER */
