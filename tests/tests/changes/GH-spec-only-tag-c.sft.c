//type:fn
//options_all:--c23
//remark:[GH #?] Spec-only code cannot declare a tag or an enumerator in a scope that code can see (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:line 16: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T1"|line 27: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T2"|line 32: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+enumerator\s+"A3"|line 41: error:\s+(spec\-only\s+code\s+would\s+declare\s+the\s+enumerator\s+"A4"|spec\-only\s+code\s+must\s+be\s+a\s+declaration)|line 47: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 52: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T6"
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-tag.  A tag in the parameter of a function is in the scope of the function's prototype,
// so only the tags and the enumerators that an expression declares are in a scope that code can see.  Every case has
// its own diagnostic at its own line.

#if TEST_NUMBER == 1
// The initializer of a variable of file scope.
[[edg::r_ghost(unsigned long g1 = sizeof(struct T1 *))]]; //! spec-only code would declare the tag "T1"
int f1(void) {
  struct T1 *p = 0;
  struct T1 { int a; };
  static_assert(_Generic(p, struct T1 *: 1, default: 2) == 2);
  return 0;
}
#elif TEST_NUMBER == 2
// An expression statement of a block.
int f2(void) {
  [[edg::r_ghost(unsigned long g2 = 0)]];
  [[edg::r_ghost(g2 = sizeof(struct T2 *))]]; //! spec-only code would declare the tag "T2"
  return 0;
}
#elif TEST_NUMBER == 3
// The enumerators of an unnamed enum type of an initializer of file scope.
[[edg::r_ghost(unsigned long g3 = sizeof(enum { A3 = 7 }))]]; //! spec-only code would declare the enumerator "A3"
int f3(void) {
  return A3;
}
#elif TEST_NUMBER == 4
// The enumerators of an unnamed enum type of an initializer in a block (in the configuration without the lowering
// of the IL the definition of the type is a declaration in the block, which is the error that the code must be a
// declaration of variables, an expression or a function definition).
int f4(void) {
  [[edg::r_ghost(unsigned long g4 = sizeof(enum { A4 = 7 }))]]; //!re (spec\-only\s+code\s+would\s+declare\s+the\s+enumerator\s+"A4"|spec\-only\s+code\s+must\s+be\s+a\s+declaration)
  return A4;
}
#elif TEST_NUMBER == 5
// A ghost local of a block is refused as before (it adds a declaration of the tag to the block: a guard).
int f5(void) {
  [[edg::r_ghost(unsigned long g5 = sizeof(struct T5 *))]]; //! spec-only code must be a declaration of variables, an expression or a function definition
  return 0;
}
#elif TEST_NUMBER == 6
// The argument of an ordinary registered attribute is spec-only code too.
[[edg::r_pre(sizeof(struct T6 *) > 0)]] void f6(int x); //! spec-only code would declare the tag "T6"
#endif
