//type:fp
//options_all:--c++20
//remark:[GH #?] What stays accepted of the storage of a spec-only variable
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// Automatic ghost locals of every initializer, constant ones included; variables of file and namespace scope with any
// storage (the rule is about a block); and the statics of a lemma's body (an ordinary function body, scanned as one).

int ext(int);
#if TEST_NUMBER == 1
struct S { S(); S(int); };
int f1(int x) {
  [[edg::r_ghost(int a = 1)]];
  [[edg::r_ghost(const int b = ext(x))]];
  [[edg::r_ghost(constexpr int c = 3)]];
  [[edg::r_ghost(S s = S(x))]];
  [[edg::r_ghost(auto d = a + b)]];
  return x;
}
#elif TEST_NUMBER == 2
[[edg::r_ghost(static int g1 = ext(1))]];
[[edg::r_ghost(extern int g2)]];
[[edg::r_ghost(thread_local int g3 = ext(2))]];
namespace N { [[edg::r_ghost(static int g4 = ext(3))]]; }
int f2(int x) { return x; }
#elif TEST_NUMBER == 3
[[edg::r_ghost(int lem(int x) {
  struct L { static int g(int z) { static int s = ext(z); return s; } };
  static int s2 = ext(x);
  thread_local int s3 = ext(x + 1);
  return L::g(x) + s2 + s3;
})]];
int f3(int x) {
  [[edg::r_ghost(int y = lem(x))]];
  return x;
}
#endif
