//type:fp
//options_all:--c++20 --clang_version=210108 --instantiate=used
//remark:[GH #?] Friend declarations that spec-only code does not make
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted: a friend of a class of the program, also in a local class of a function, a friend of a class
// template that spec-only code instantiates, and a local class of a lemma that has no friend.

struct S {
  friend int f(S) { return 1; }
  friend int h(S);
};
template <class T> struct B {
  friend int g(B) { return 2; }
  int v = 0;
};
int k(int);
void user() {
  struct L {
    friend int ::k(int);
  };
}
[[edg::r_ghost(void l(int q) {
  struct L {
    int v;
  };
  B<int> b;
  S s;
  (void)f(s);
  (void)g(b);
})]];
