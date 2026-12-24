//type:fn
//options_all:--c++20 --clang_version=210108 --instantiate=used
//remark:[GH #?] A friend that only argument-dependent lookup finds is no function of the program in a set with a spec-only one
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:line 25: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 36: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 46: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 55: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 64: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 75: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// Normal lookup does not see a function that only a friend declaration declares: the program without the spec-only
// code goes on to an enclosing scope.  A set of spec-only functions and such friends is as a set of spec-only
// functions: its name can only be used in spec-only code, at the name (otherwise the friend is selected, silently,
// where the program without the spec-only code selects an outer function).  The same holds, where the body of a
// template is scanned late, for a function declared after the template.  Every case has its own error at its own line.

struct Tag { };

#if TEST_NUMBER == 1
// An outer function with an rvalue reference parameter; the friend in the set has a const one.
namespace N { struct K; }
constexpr int h(N::K &&);
namespace N {
  struct K { friend constexpr int h(const K &) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
  constexpr int g() { return h(K()); } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
constexpr int h(N::K &&) { return 2; }
int b = N::g();
#elif TEST_NUMBER == 2
// An outer function object.
struct Fn { template <class T> constexpr int operator()(T) const { return 2; } };
inline constexpr Fn h{};
namespace N {
  struct K { friend constexpr int h(K) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
  constexpr int g() { return h(K()); } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
int b = N::g();
#elif TEST_NUMBER == 3
// The same, in the definition of a template.
struct Fn { template <class T> constexpr int operator()(T) const { return 2; } };
inline constexpr Fn h{};
namespace N {
  struct K { friend constexpr int h(K) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
  template <class T> constexpr int gt(T t) { return h(t); } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
int b = N::gt(N::K());
#elif TEST_NUMBER == 4
// A friend template, and a call with a template argument list.
template <class T> constexpr int h(const T &) { return 2; }
namespace N {
  [[edg::r_ghost(void h(Tag t) { })]];
  struct K { template <class T> friend constexpr int h(T) { return 1; } };
  template <class T> constexpr bool r(T t) { return requires { h<T>(t); }; } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
bool b = N::r(N::K());
#elif TEST_NUMBER == 5
// An outer class, the name of which the set hides.
struct h { int v; constexpr h(int) : v(2) {} constexpr operator int() const { return v; } };
namespace N {
  struct K { constexpr operator int() const { return 0; } friend constexpr int h(K) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
  constexpr int g() { return h(K()); } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
int b = N::g();
#elif TEST_NUMBER == 6
// Where template bodies are scanned late: a function declared after the template is not a function of the program at
// the definition.
namespace N { struct K; }
constexpr int h(N::K &) { return 2; }
namespace N {
  struct K {};
  [[edg::r_ghost(void h(Tag t) { })]];
  template <class T> constexpr int g(T t) { return h(t); } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
  constexpr int h(const K &) { return 1; }
}
int b = N::g(N::K());
#endif
