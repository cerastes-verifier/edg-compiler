//type:fp
//options:--c++20 --clang_version=210108
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//remark:[GH #?] A contract repeated on a block-scope declaration is kept (C++)
//
// See GH-later-contracts-kept-block-c.sft.c.
// 12/28/26  [GH #?]

extern int gv;
[[edg::r_pre(1 < 2)]] int v(int n);
[[edg::r_pre(gv < static_cast<int>(sizeof(decltype(gv + 0))))]] int w(int n);
namespace ns {
  [[edg::r_pre(gv > 0)]] void x();
}

void u(int loc) {
  [[edg::r_pre(1 < 2)]] int v(int n);
  [[edg::r_pre(gv < static_cast<int>(sizeof(decltype(gv + 0))))]] int w(int n);
  v(1);
  w(loc);
}

struct S {
  void m() {
    [[edg::r_pre(1 < 2)]] int v(int n);
    v(2);
  }
};

template <class T> void t(T n) {
  [[edg::r_pre(1 < 2)]] int v(int n);
  v(n);
}
void use() { t(1); S().m(); }
