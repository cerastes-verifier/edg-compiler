//type:rp
//options_all:--c++20
//remark:[GH #?] Spec-only code is not in the code that the back ends generate
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/10/26  [GH #?]
//
// What the spec-only code of an attribute declares and does is not in the program that the generating back ends
// (the one for C and the one for C++) write: a lemma, a ghost variable, a ghost local with its initializer, its
// assignments and a call of a lemma.  Every one of them writes the variable sink, so the program that is
// generated returns zero only without them; the ordinary code still runs.

int sink = 0;
struct P { int a; int b; };
[[edg::r_ghost(void bad(int n) { sink = n; })]];
[[edg::r_ghost(int gv = 7)]];
namespace N {
  [[edg::r_ghost(int nv = 4)]];
  [[edg::r_ghost(void nbad(int n) { sink = n; })]];
  int real() { return 1; }
}
extern "C" {
  [[edg::r_ghost(void cbad(int n) { sink = n; })]];
}
int f(int x) {
  [[edg::r_ghost(int g = x + gv)]];
  [[edg::r_ghost(P p = { x, 2 })]];
  [[edg::r_ghost(p.a = p.b + 1)]];
  {
    [[edg::r_ghost(int h = 2)]];
    [[edg::r_ghost(h = h + g)]];
    [[edg::r_ghost(bad(h))]];
  }
  switch (x) {
    case 1:
      [[edg::r_ghost(g = 7)]];
      return 1;
    case 2:
      [[edg::r_ghost(N::nbad(g))]];
      return 2;
    default:
      break;
  }
  [[edg::r_ghost(cbad(g))]];
  [[edg::r_ghost(g = g + 1)]];
  int ord = 0;
  for (int i = 0; i < x; ++i) {
    [[edg::r_ghost(int k = i)]];
    ord += i + 1;
  }
  return ord + N::real() - 1;
}
int main() {
  return f(3) == 6 && sink == 0 ? 0 : 1;
}
