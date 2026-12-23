//type:fp
//options_all:--c++20 --gnu_version=150000
//remark:[GH #?] A registered attribute that has to be on the first declaration of a function (RAF_FIRST_DECLARATION)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// The accepted uses in GNU C++ mode (see GH-first-decl-gnu).
#if TEST_NUMBER == 1
// A friend declaration as the first declaration, repeated later.
struct S;
struct S { [[edg::r_first]] friend void g(S); };
void g(S);
[[edg::r_first]] void g(S);
struct U { [[edg::r_first]] void m(); };
struct V { [[edg::r_first]] friend void U::m(); };
#endif /* TEST_NUMBER */
