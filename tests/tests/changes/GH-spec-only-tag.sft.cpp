//type:fn
//options_all:--c++20
//remark:[GH #?] Spec-only code cannot declare a tag in a scope that code can see
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:line 21: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T1"|line 29: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"U2"|line 32: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T3"|line 41: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T4"|line 47: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T5"|line 59: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T6"|line 65: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 70: error:\s+spec\-only\s+code\s+would\s+declare\s+the\s+tag\s+"T8"
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The tag of an elaborated type specifier that is not declared yet is declared in the innermost enclosing scope that
// is not a function prototype or a class: in C++ the spec-only code would declare it in the scope where the code
// stands, and code that is not spec-only would find it (the program that is compiled without the code would not have
// it).  Spec-only code can declare a tag only in the body of a function that it defines.  Every case has its own
// diagnostic at its own line.

template <class A, class B> constexpr bool same = false;
template <class A> constexpr bool same<A, A> = true;

#if TEST_NUMBER == 1
// A lemma's parameter.
[[edg::r_ghost(void lem1(struct T1 *q) { })]]; //! spec-only code would declare the tag "T1"
namespace N1 {
  struct T1 *p;
  struct T1 { int a; };
  static_assert(!same<decltype(p), T1 *>);
}
#elif TEST_NUMBER == 2
// A union tag in a lemma's parameter, a pointer to a pointer.
[[edg::r_ghost(void lem2(union U2 **q) { })]]; //! spec-only code would declare the tag "U2"
#elif TEST_NUMBER == 3
// The initializer of a variable of file scope.
[[edg::r_ghost(unsigned long g3 = sizeof(struct T3 *))]]; //! spec-only code would declare the tag "T3"
namespace N3 {
  struct T3 *p;
  struct T3 { int a; };
  static_assert(!same<decltype(p), T3 *>);
}
#elif TEST_NUMBER == 4
// A variable of namespace scope.
namespace N4 {
  [[edg::r_ghost(unsigned long g4 = sizeof(struct T4 *))]]; //! spec-only code would declare the tag "T4"
}
#elif TEST_NUMBER == 5
// An expression statement of a block.
int f5() {
  [[edg::r_ghost(unsigned long g5 = 0)]];
  [[edg::r_ghost(g5 = sizeof(struct T5 *))]]; //! spec-only code would declare the tag "T5"
  {
    struct T5 *p = nullptr;
    struct T5 { int a; };
    static_assert(!same<decltype(p), T5 *>);
  }
  return 0;
}
#elif TEST_NUMBER == 6
// The argument of a call of a lemma in a block.
[[edg::r_ghost(void lem6(void *q) { })]];
int f6() {
  [[edg::r_ghost(lem6((struct T6 *)nullptr))]]; //! spec-only code would declare the tag "T6"
  return 0;
}
#elif TEST_NUMBER == 7
// A ghost local of a block is refused as before (it adds a declaration of the tag to the block: a guard).
int f7() {
  [[edg::r_ghost(unsigned long g7 = sizeof(struct T7 *))]]; //! spec-only code must be a declaration of variables, an expression or a function definition
  return 0;
}
#elif TEST_NUMBER == 8
// The argument of an ordinary registered attribute is spec-only code too.
[[edg::r_pre(sizeof(struct T8 *) > 0)]] void f8(int x); //! spec-only code would declare the tag "T8"
#endif
