//type:fp
//options_all:--g++ --c++20
//remark:[GH #?] Statement expressions in real code stay as they are
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// A statement expression in the code of the function, next to spec-only code (the check is of the code that is
// spec-only), and in the argument of another registered attribute (the program that embeds the front end reads the
// argument and has its own rule).

#if TEST_NUMBER == 1
int f1(int x) {
  int y = ({ int t = x + 1; t * 2; });
  [[edg::r_ghost(int g = x + y)]];
  [[edg::r_ghost(g = g + 1)]];
  return ({ if (y) y += 1; y; });
}
#elif TEST_NUMBER == 2
[[edg::r_pre(({ int t = 1; t > 0; }))]] void f2(int x);
#endif
