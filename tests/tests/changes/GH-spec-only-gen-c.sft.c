//type:rp
//options_all:--c23
//remark:[GH #?] Spec-only code is not in the code that the back ends generate in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/10/26  [GH #?]
//
// The same as GH-spec-only-gen in C23: the program that is generated returns zero only without the lemma, the
// ghost variable, the ghost locals with their initializers and the statements of spec-only code.

int sink = 0;
[[edg::r_ghost(void bad(int n) { sink = n; })]];
[[edg::r_ghost(int gv = 7)]];
int f(int x) {
  [[edg::r_ghost(int g = x + gv)]];
  {
    [[edg::r_ghost(int h = 2)]];
    [[edg::r_ghost(h = h + g)]];
    [[edg::r_ghost(bad(h))]];
  }
  switch (x) {
    case 1:
      [[edg::r_ghost(g = 7)]];
      return 1;
    default:
      break;
  }
  [[edg::r_ghost(bad(g))]];
  [[edg::r_ghost(g = g + 1)]];
  int ord = 0;
  for (int i = 0; i < x; ++i) {
    [[edg::r_ghost(int k = i)]];
    ord += i + 1;
  }
  return ord;
}
int main(void) {
  return f(3) == 6 && sink == 0 ? 0 : 1;
}
