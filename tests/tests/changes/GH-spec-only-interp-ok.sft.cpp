//type:fp
//options_all:--c++20 --gnu_version=150000
//remark:[GH #?] Constant evaluation does not run a spec-only statement of a statement expression
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// See GH-spec-only-interp: a statement expression without spec-only code is
// evaluated, and one with spec-only code is an ordinary expression where its
// value does not have to be a constant.
void f(int x) {
  constexpr int k = ({ int r = 1; r = r + 1; r; });
  static_assert(k == 2);
  static_assert(({ int r = 1; r; }) == 1);
  switch (x) {
  case ({ int r = 3; r; }): break;
  }
  // Not evaluated at compile time: run at run time, as before.
  int v = ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; });
  const int c = ({ int r = 1; [[edg::r_ghost(r = 2)]]; r; });
  int w = c + v;
  decltype(({ int r = 1; [[edg::r_ghost(r = 2)]]; r; })) d = 0;
  int sz = sizeof(({ int r = 1; [[edg::r_ghost(r = 2)]]; r; }));
  (void)w; (void)d; (void)sz;
}
