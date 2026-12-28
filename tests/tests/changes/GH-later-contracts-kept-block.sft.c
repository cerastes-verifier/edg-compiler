//type:fp
//options:--c23 --clang_version=210108
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//remark:[GH #?] A contract repeated on a block-scope declaration is kept
//
// The argument expressions of an attribute on a declaration in a function body
// are in the function's memory region, so that the attribute of such a later
// declaration that is kept on the routine refers to them as an attached one
// does.
// 12/28/26  [GH #?]

extern int gv;
[[edg::r_pre(1 < 2)]] int v(int n);
[[edg::r_pre(gv < (int)sizeof(gv + 0))]] int w(int n);

void u(int loc) {
  int arr[3];
  [[edg::r_pre(1 < 2)]] int v(int n);
  [[edg::r_pre(gv < (int)sizeof(gv + 0))]] int w(int n);
  [[edg::r_pre(gv < (int)sizeof(gv + 0))]] int w(int n);
  v(1);
  w(loc);
}
