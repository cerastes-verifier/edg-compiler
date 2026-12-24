//type:fn
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A call of a set of functions with a spec-only one that selects no function of the program
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:12
//match_regex:line 25: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 33: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 45: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 52: error:\s+function\s+"(A::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 60: error:\s+function\s+"(A::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 67: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 73: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 83: error:\s+function\s+"(A::)?begin(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 89: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 96: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 104: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 114: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// A set of functions that lookup finds can have functions of the program and spec-only ones (one scope, a
// using-directive, a using-declaration, argument-dependent lookup).  When overload resolution selects a function of
// the program it is the one that the program without the spec-only code selects.  Every other outcome (no viable
// function, an ambiguity, a spec-only function selected) is the error that the name of the spec-only function can
// only be used in spec-only code, at the name, also where the failure would be silent.  Every case has its own error
// at its own line.

struct Tag { };
namespace A { struct S { }; }

#if TEST_NUMBER == 1
// An ambiguity with a spec-only function in a requires-expression.
constexpr int h(long) { return 1; }
constexpr int h(int *) { return 1; }
[[edg::r_ghost(void h(unsigned long x) { })]];
template <class T> constexpr bool r(T t) { return requires { h(t); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = r(1);
#elif TEST_NUMBER == 2
// The same in SFINAE, the functions found through using-directives.
namespace M { constexpr int h(long) { return 1; } }
namespace N { [[edg::r_ghost(void h(unsigned long x) { })]]; }
using namespace M;
using namespace N;
template <class T> constexpr auto p(T t, int) -> decltype(h(t), 1) { return 1; } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
template <class T> constexpr int p(T, long) { return 2; }
int b = p(1, 0);
#elif TEST_NUMBER == 3
// Through a using-declaration in a block.
namespace N {
  constexpr int h(long) { return 1; }
  constexpr int h(int *) { return 1; }
  [[edg::r_ghost(void h(unsigned long x) { })]];
}
template <class T> constexpr bool r(T t) {
  using N::h;
  return requires { h(t); }; //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
bool b = r(1);
#elif TEST_NUMBER == 4
// A spec-only function that argument-dependent lookup adds is selected.
constexpr int h(double) { return 2; }
namespace A { [[edg::r_ghost(void h(S x) { })]]; }
template <class T> constexpr bool r(T t) { return requires { h(t); }; } //!re function\s+"(A::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = r(A::S());
#elif TEST_NUMBER == 5
// An ambiguity with a spec-only function that argument-dependent lookup adds.
namespace A {
  constexpr int h(S, long) { return 1; }
  [[edg::r_ghost(void h(S x, unsigned long y) { })]];
}
template <class T> concept C = requires(T t) { h(t, 1); }; //!re function\s+"(A::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = C<A::S>;
#elif TEST_NUMBER == 6
// A deleted spec-only function that is selected: the requires-expression fails before a node names it.
constexpr int h(long) { return 1; }
constexpr int h(int *) { return 1; }
[[edg::r_ghost(void h(int x) = delete)]];
template <class T> constexpr bool r(T t) { return requires { h(t); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = r(1);
#elif TEST_NUMBER == 7
// An ambiguity that is not in a SFINAE context (the message of an ambiguity before).
void h(long) { }
[[edg::r_ghost(void h(unsigned long x) { })]];
void f() { h(1); } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 8
// The range-based for statement: an ambiguity of "begin" found by argument-dependent lookup.
namespace A {
  struct R { };
  int *begin(R const&) { return nullptr; }
  int *end(R const&) { return nullptr; }
  [[edg::r_ghost(int *begin(R const& r, int x = 0) { return nullptr; })]];
}
void f(A::R const r) {
  for (int v : r) { } //!re function\s+"(A::)?begin(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 9
// A spec-only function declared after the template: the dependent call sees it when it is instantiated.
constexpr int h(long) { return 1; }
constexpr int h(double) { return 2; }
template <class T> constexpr bool r(T t) { return requires { h(t); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(void h(int x) { })]];
bool b = r(1);
#elif TEST_NUMBER == 10
// A noexcept-specifier.
void h(long) noexcept { }
[[edg::r_ghost(void h(unsigned long x) { })]];
template <class T> void f(T t) noexcept(noexcept(h(t))) { } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
void g() { f(1); }
#elif TEST_NUMBER == 11
// The extension of g++ that chooses a function by its worst conversion: the spec-only function makes the sets of the
// best matches of the arguments disjoint, and no function is selected.
constexpr int h(int, long) { return 1; }
constexpr int h(int *, int) { return 1; }
[[edg::r_ghost(void h(long x, int y) { })]];
template <class T> constexpr bool r(T t) { return requires { h(t, t); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = r(1);
#elif TEST_NUMBER == 12
// A LIMIT: no function is viable, with or without the spec-only one, so that the program without the spec-only code
// compiles (static_assert(!C<Z>) holds there) and with it the call is the error.  The outcome is not the same in
// every such set (one function of the program takes another path than a set does, and functions declared later are
// not seen alike), so no such set is let through.
struct Z { };
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];
template <class T> concept C = requires(T t) { h(t); }; //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = C<Z>;
#endif
