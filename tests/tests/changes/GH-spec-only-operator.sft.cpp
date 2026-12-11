//type:fn
//options_all:--c++20
//remark:[GH #?] Spec-only code cannot declare an operator function
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:line 27: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 33: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 39: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 47: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 53: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 57: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 60: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 64: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// An operator in an expression is not looked up by name where the check of the name of a spec-only function stands,
// so that check never applied to an operator function.  One spec-only operator function in a namespace hid the
// operators of the scopes around it from the code of the namespace: the code silently used a built-in operator or
// another function (the operator of an enclosing scope, or one found by argument-dependent lookup) in the place of the
// operator of the program without the spec-only code (a requires-expression and a defaulted comparison also saw a
// different set).  A spec-only operator function is an error, a literal operator function and the operators new and
// delete too.  Every case has its own error at its own line.

namespace M { struct S { int v; constexpr operator int() const { return v; } }; }
struct Tag { };
constexpr int operator+(M::S a, M::S b) { return 100; }
constexpr bool operator==(M::S a, M::S b) { return false; }
constexpr int operator""_x(const char* s) { return 100; }

#if TEST_NUMBER == 1
// The operator of an enclosing scope is hidden: the built-in operator is used for the conversions of the operands.
namespace N1 {
  [[edg::r_ghost(void operator+(Tag a, Tag b) { })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
  constexpr int r = M::S{1} + M::S{2};
}
#elif TEST_NUMBER == 2
// A function that is not a constant expression.
namespace N2 {
  [[edg::r_ghost(void operator==(Tag a, Tag b) { })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
  int f(M::S a, M::S b) { return a == b ? 3 : 100; }
}
#elif TEST_NUMBER == 3
// A defaulted comparison of a class of the namespace.
namespace N3 {
  [[edg::r_ghost(void operator==(Tag a, Tag b) { })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
  struct S { M::S m; constexpr bool operator==(const S&) const = default; };
}
#elif TEST_NUMBER == 4
// The function that argument-dependent lookup finds is chosen in the place of the operator of the enclosing scope.
namespace M4 { struct S { }; constexpr int operator-(S, long) { return 7; } }
constexpr int operator-(M4::S, int) { return 100; }
namespace N4 {
  [[edg::r_ghost(void operator-(Tag a, Tag b) { })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
  constexpr int r = M4::S{} - 1;
}
#elif TEST_NUMBER == 5
// A literal operator function (it would hide the one of the program for the literals of the namespace).
namespace N5 {
  [[edg::r_ghost(constexpr int operator""_x(long double d) { return 1; })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
}
#elif TEST_NUMBER == 6
// An operator at file scope hides nothing, and is an error as well: the rule is by what the declaration is.
[[edg::r_ghost(void operator+(Tag a, Tag b) { })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
#elif TEST_NUMBER == 7
// The operators new and delete.
[[edg::r_ghost(void* operator new(unsigned long n, int tag) { return 0; })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
#elif TEST_NUMBER == 8
// A comparison operator with a class of the program.
struct C8 { };
[[edg::r_ghost(bool operator<(C8, C8) { return true; })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
#endif
