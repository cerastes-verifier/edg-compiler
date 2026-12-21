//type:fn
//options_all:--c++20
//remark:[GH #?] A typedef of a function type declared again with other attributes
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:11
//match_regex:(line 17: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 21: error: attribute\s+"edg::r_tany"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 25: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 29: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 33: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 37: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 40: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 47: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 51: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 55: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 59: error: attribute\s+"edg::r_tany"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration)
// 12/21/26  [GH #?]
//
// A typedef keeps the type of its first declaration, so a later declaration
// with other registered attributes of the function type would lose them
// silently: it is an error, as is a declaration without them after one with
// them.

#if TEST_NUMBER == 1
// Another condition.
typedef int F1(int x) [[edg::r_tpre(x > 0)]];
typedef int F1(int x) [[edg::r_tpre(x > 1)]];
#elif TEST_NUMBER == 2
// Another attribute.
typedef int F2(int x) [[edg::r_tpre(x > 0)]];
typedef int F2(int x) [[edg::r_tany(x > 0)]];
#elif TEST_NUMBER == 3
// The later declaration has none.
typedef int F3(int x) [[edg::r_tpre(x > 0)]];
typedef int F3(int x);
#elif TEST_NUMBER == 4
// The first declaration has none.
typedef int F4(int x);
typedef int F4(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 5
// One more.
typedef int F5(int x) [[edg::r_tpre(x > 0)]];
typedef int F5(int x) [[edg::r_tpre(x > 0)]] [[edg::r_tpre(x < 9)]];
#elif TEST_NUMBER == 6
// The other order.
typedef int F6(int x) [[edg::r_tpre(x > 0)]] [[edg::r_tpre(x < 9)]];
typedef int F6(int x) [[edg::r_tpre(x < 9)]] [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 7
// Through a typedef that names another typedef.
typedef int F7(int x) [[edg::r_tpre(x > 0)]];
typedef int G7(int x);
typedef F7 G7;
#elif TEST_NUMBER == 8
// With a using-declaration between.
namespace N8 { typedef int F8(int x) [[edg::r_tpre(x > 0)]]; }
using N8::F8;
typedef int F8(int x);
#elif TEST_NUMBER == 9
// An alias-declaration of the same type.
typedef int F9(int x) [[edg::r_tpre(x > 0)]];
using F9 = int(int x);
#elif TEST_NUMBER == 10
// In a namespace that is opened again.
namespace N10 { typedef int F10(int x) [[edg::r_tpre(x > 0)]]; }
namespace N10 { typedef int F10(int x) [[edg::r_tpre(x > 1)]]; }
#elif TEST_NUMBER == 11
// An attribute without the flag RAF_MUST_MATCH.
typedef int F11(int x) [[edg::r_tany(x > 0)]];
typedef int F11(int x) [[edg::r_tany(x > 1)]];
#endif
