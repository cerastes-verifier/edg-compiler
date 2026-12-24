//type:fn
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A set of functions with a spec-only one cannot be used other than as the callee of a call
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:19
//match_regex:line 23: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 31: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 38: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 45: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 51: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 57: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 64: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 71: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 78: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 85: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 92: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 99: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 105: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 111: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 118: error:\s+function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 125: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 132: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 140: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 147: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// A set of functions that lookup finds with a spec-only function and functions of the program cannot be used as a
// value: the number of its functions changes what template argument deduction and a target type do, silently in a
// requires-expression and SFINAE, though the spec-only function is selected by nothing.  Its name is the error unless
// "(" follows it directly (or it has an explicit template argument list).  Every case has its own error at its own line.

struct Tag { };

#if TEST_NUMBER == 1
// An argument.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

void take(void (*p)(long)) { }
void f() { take(h); } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 2
// The deduction of an argument: two functions match the pattern, the parameter is not deduced, and the
// requires-expression fails silently.
void h(long *) { }
void h(double) { }
[[edg::r_ghost(void h(int *x) { })]];
template <class A, class T> constexpr int g(void (*)(A *), T) { return 1; }
template <class T> constexpr bool r(T t) { return requires { g(h, t); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = r(1);
#elif TEST_NUMBER == 3
// The operand of "&" in a requires-expression.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

template <class T> constexpr bool r() { return requires { static_cast<void (*)(T)>(&h); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
bool b = r<long>();
#elif TEST_NUMBER == 4
// An initializer with a deduced type.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

auto p = &h; //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 5
// An initializer with a target type.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

void (*p)(long) = h; //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 6
// A reference.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

void (&p)(long) = h; //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 7
// A braced initializer.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

typedef void (*F)(long);
F a[] = { h }; //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 8
// A returned value.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

typedef void (*F)(long);
F g() { return h; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 9
// A default argument.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

typedef void (*F)(long);
void g(F f = h); //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 10
// A template argument.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

template <void (*F)(long)> struct W { };
W<h> w; //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 11
// An arm of a conditional.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

typedef void (*F)(long);
F g(bool b) { return b ? static_cast<F>(nullptr) : h; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 12
// A trailing return type.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

typedef void (*F)(long);
template <class T> constexpr auto p(int) -> decltype(static_cast<F>(h), 1) { return 1; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 13
// A LIMIT: a parenthesized callee is refused (the program without the spec-only code calls the same function).
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

void f() { (h)(1L); } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 14
// The same for the address of the set in parentheses.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

void f() { (&h)(1L); } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 15
// The operand of "&" of a qualified name.
namespace N {
  void h(long) { }
  [[edg::r_ghost(void h(Tag t) { })]];
}
void (*p)(long) = &N::h; //!re function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 16
// A spec-only function declared after the template: the rescan of the instantiation sees it in the set, where
// the program without the spec-only code does not (the deduction of the argument).
void h(long *) { }
void h(double) { }
template <class A, class T> constexpr int g(void (*)(A *), T) { return 1; }
template <class T> constexpr bool r(T t) { return requires { g(h, t); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(void h(int *x) { })]];
bool b = r(1);
#elif TEST_NUMBER == 17
// The same for a target type that depends on the template parameter.
void h(long) { }
void h(double) { }
template <class T> constexpr bool r() { return requires { static_cast<void (*)(T)>(h); }; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
[[edg::r_ghost(void h(int x) { })]];
bool b = r<int>();
#elif TEST_NUMBER == 18
// An expression statement.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

void f() { h; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 19
// An unevaluated operand.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

typedef void (*F)(long);
constexpr unsigned long n = sizeof(static_cast<F>(h)); //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#endif
