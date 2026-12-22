//type:fn
//options_all:--c++20
//remark:[GH #?] A typedef of a function type declared again with attributes that read the same and bind differently
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:(line 19: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 25: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 29: error: attribute\s+"edg::r_tpost"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 33: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 37: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration)
// 12/22/26  [GH #?]
//
// The attributes of two declarations of a typedef are compared as they bind,
// not as they are written: a later declaration whose attributes read the same
// and name another entity is an error.

#if TEST_NUMBER == 1
// The same text finds another variable.
int g1;
namespace N1 { typedef int F(int x) [[edg::r_tpre(x > g1)]]; }
namespace N1 {
  int g1;
  typedef int F(int x) [[edg::r_tpre(x > g1)]];
}
#elif TEST_NUMBER == 2
// A parameter that shadows a variable in one declaration only.
int x2;
typedef int F2(int x2) [[edg::r_tpre(x2 > 0)]];
typedef int F2(int y) [[edg::r_tpre(x2 > 0)]];
#elif TEST_NUMBER == 3
// The result against a parameter.
typedef int F3(int x) [[edg::r_tpost(r, r > 0)]];
typedef int F3(int x) [[edg::r_tpost(r, x > 0)]];
#elif TEST_NUMBER == 4
// The second parameter against the first.
typedef int F4(int x, int y) [[edg::r_tpre(x > 0)]];
typedef int F4(int x, int y) [[edg::r_tpre(y > 0)]];
#elif TEST_NUMBER == 5
// The names of two parameters exchanged.
typedef int F5(int x, int y) [[edg::r_tpre(x > 0)]];
typedef int F5(int y, int x) [[edg::r_tpre(x > 0)]];
#endif
