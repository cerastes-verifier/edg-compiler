//type:fn
//options_all:--c++20
//remark:[GH #?] Spec-only code cannot name an entity that exists, and does not mark one
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:11
//match_regex:line 26: error:\s+variable "M::w1" was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again|line 30: error:\s+function\s+"M::h(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again|line 36: error:\s+variable\s+"M::w3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again|line 43: error:\s+variable\s+"G4::g4"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again|line 47: error:\s+variable\s+"e5"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it|line 52: error:\s+function\s+"h6(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it|line 58: error:\s+variable\s+"g7"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again|line 64: error:\s+function\s+"S8::m(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it|line 71: error:\s+variable\s+"M9::w9"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again|line 76: error:\s+function\s+"M10::h10(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again|line 82: error:\s+function\s+"M11::operator==(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// A using-declaration in spec-only code names an entity that exists (it declares nothing): the code would have marked
// that entity spec-only, and the program that is compiled without the spec-only code would have lost it.  The code
// must declare an entity of its own: a using-declaration, or any declaration that resolves to an entity that exists,
// is an error, and the entity is not marked (the uses of its name after the code are not errors of their own: each
// case has its one error, at its own line).

namespace M {
  int v = 1;
  int h(int x) { return x + 1; }
  int h(long x) { return 0; }
  int w1, w2, w3;
}
int before() { return M::v + M::h(1); }

#if TEST_NUMBER == 1
// A using-declaration of a variable.
[[edg::r_ghost(using M::w1)]]; //!re variable "M::w1" was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
int after1() { return M::w1; }
#elif TEST_NUMBER == 2
// A using-declaration of a function (the overloads).
[[edg::r_ghost(using M::h)]]; //!re function\s+"M::h(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
int after2() { return M::h(1) + M::h(1L); }
#elif TEST_NUMBER == 3
// A using-declaration in a namespace that is not the global one.
namespace Out {
  namespace In {
    [[edg::r_ghost(using M::w3)]]; //!re variable\s+"M::w3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
  }
}
int after3() { return M::w3; }
#elif TEST_NUMBER == 4
// A using-declaration of a ghost variable.
namespace G4 { [[edg::r_ghost(int g4 = 0)]]; }
[[edg::r_ghost(using G4::g4)]]; //!re variable\s+"G4::g4"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
#elif TEST_NUMBER == 5
// A declaration of a variable that exists.
extern int e5;
[[edg::r_ghost(extern int e5)]]; //!re variable\s+"e5"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
int after5() { return e5; }
#elif TEST_NUMBER == 6
// A definition of a function that is declared.
int h6(int x);
[[edg::r_ghost(int h6(int x) { return x; })]]; //!re function\s+"h6(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
int after6() { return h6(1); }
#elif TEST_NUMBER == 7
// A declaration of a variable of a block that exists (a block extern): the variable is not marked.
int g7 = 1;
int f7() {
  [[edg::r_ghost(extern int g7)]]; //!re variable\s+"g7"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
  return g7;
}
#elif TEST_NUMBER == 8
// A declaration of a member of a class outside the class.
struct S8 { void m(); int a; };
[[edg::r_ghost(void S8::m() { a = 1; })]]; //!re function\s+"S8::m(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
void f8(S8& s) { s.m(); }
#elif TEST_NUMBER == 9
// The namespace with the variable and the using-declaration of it come from one macro expansion: the tokens of an
// expansion have one source position, so the declaration is decided by what it is (a using-declaration), not where it
// stands.
#define DECL_V9(ns, name) namespace ns { int name = 1; } [[edg::r_ghost(using ns::name)]];
DECL_V9(M9, w9) //!re variable\s+"M9::w9"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
int after9() { return 0; }
#elif TEST_NUMBER == 10
// The same with a function, from an object-like macro.
#define DECL_F10 namespace M10 { int h10(int x) { return x + 1; } } [[edg::r_ghost(using M10::h10)]];
DECL_F10 //!re function\s+"M10::h10(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
int after10() { return M10::h10(1); }
#elif TEST_NUMBER == 11
// A using-declaration of an operator function: the error is the using-declaration's (it declares nothing), not the one
// of a spec-only operator function.
namespace M11 { struct S { }; constexpr bool operator==(S, S) { return true; } }
[[edg::r_ghost(using M11::operator==)]]; //!re function\s+"M11::operator==(\(.*\))?"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+declare\s+it\s+again
#endif
