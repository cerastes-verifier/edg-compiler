//type:fn
//options_all:--c++20
//remark:[GH #?] A spec-only variable can have the type of an aggregate
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/10/26  [GH #?]
//
// What stays accepted: a class type without a constructor or a destructor to call (and an array of one).

#if TEST_NUMBER == 1
// Trivial classes (aggregates) and arrays of them are fine.
struct P { int a; int b; };
struct Q { P p; int c; };
[[edg::r_ghost(P gp = { 1, 2 })]];
[[edg::r_ghost(P ga[2] = { })]];
int f1(int x) {
  [[edg::r_ghost(P p = { x, 2 })]];
  [[edg::r_ghost(Q q = { { x, 1 }, 2 })]];
  [[edg::r_ghost(p.a = q.c)]];
  return x;
}
#endif
