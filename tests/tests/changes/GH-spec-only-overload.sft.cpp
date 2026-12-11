//type:fn
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A set of spec-only overloads cannot be named by code that is not spec-only
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:line 27: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 34: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 42: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 49: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 55: error:\s+function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// Name lookup stops at the innermost scope that has the name.  A set of spec-only functions in a scope hides the
// function of an enclosing scope that the program without the spec-only code would have found, and when overload
// resolution finds no viable function in the set (in a requires-expression or in SFINAE, where it is not an error) no
// function is selected, so no spec-only function is named by a call, and nothing was refused: a requires-expression
// said false where the erased program says true.  A set whose routines are all spec-only is refused outside spec-only
// code at the name, as a single spec-only function is.  (A set that has a function of the program too is not
// refused here.)  Every case has its own error at its own line.

struct Tag { };
struct Tag2 { };
constexpr int h(long) { return 1; }

#if TEST_NUMBER == 1
// A requires-expression.
namespace N1 {
  [[edg::r_ghost(void h(Tag t) { })]];
  [[edg::r_ghost(void h(Tag2 t) { })]];
  template <class T> concept C1 = requires(T t) { h(t); }; //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 2
// SFINAE.
namespace N2 {
  [[edg::r_ghost(void h(Tag t) { })]];
  [[edg::r_ghost(void h(Tag2 t) { })]];
  template <class T> constexpr auto p(T t, int) -> decltype(h(t), 1) { return 1; } //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
  template <class T> constexpr int p(T t, long) { return 2; }
}
#elif TEST_NUMBER == 3
// A call in a function.
namespace N3 {
  [[edg::r_ghost(void h(Tag t) { })]];
  [[edg::r_ghost(void h(Tag2 t) { })]];
  void f3() { h(Tag()); } //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 4
// An unevaluated operand.
namespace N4 {
  [[edg::r_ghost(void h(Tag t) { })]];
  [[edg::r_ghost(void h(Tag2 t) { })]];
  constexpr unsigned long s4 = sizeof(h(Tag())); //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 5
// A set in the global scope.
[[edg::r_ghost(void g5(Tag t) { })]];
[[edg::r_ghost(void g5(Tag2 t) { })]];
void f5() { g5(Tag()); } //!re function\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#endif
