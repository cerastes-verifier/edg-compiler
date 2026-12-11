//type:fn
//options_all:--c23
//remark:[GH #?] What stays accepted of the storage of a spec-only variable (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// Automatic ghost locals (register, constexpr and const ones included) and variables of file scope with any storage.

int ext(int);
#if TEST_NUMBER == 1
int f1(int x) {
  [[edg::r_ghost(int a = 1)]];
  [[edg::r_ghost(const int b = ext(x))]];
  [[edg::r_ghost(register int r = 2)]];
  return x;
}
#elif TEST_NUMBER == 2
[[edg::r_ghost(static int g1 = 1)]];
[[edg::r_ghost(extern int g2)]];
[[edg::r_ghost(static thread_local int g3 = 2)]];
int f2(int x) { return x; }
#endif
