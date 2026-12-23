//type:fn
//options_all:--c++20
//remark:[GH #?] A typedef declared again with other attributes of a function type inside its type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:29
//match_regex:(line 23: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+22\b|line 27: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+26\b|line 31: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+30\b|line 35: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+34\b|line 39: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+38\b|line 43: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+42\b|line 47: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+46\b|line 51: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+50\b|line 55: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+54\b|line 59: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+58\b|line 63: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+62\b|line 67: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+66\b|line 71: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+70\b|line 75: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+74\b|line 79: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+78\b|line 84: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+82\b|line 89: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+88\b|line 94: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+93\b|line 98: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+97\b|line 102: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+101\b|line 106: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+105\b|line 110: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+109\b|line 114: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+113\b|line 118: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+117\b|line 122: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+121\b|line 127: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+126\b|line 133: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+131\b|line 138: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+137\b|line 143: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+142\b)
//match_regex:^1 error detected in the compilation of
// 12/23/26  [GH #?]
//
// A typedef keeps the type of its first declaration, so the registered
// attributes (RAF_TYPEDEF_FUNCTION_TYPE) of a function type anywhere inside
// the type of a later declaration would be lost: it is an error when they
// are not equivalent to those of the first.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int G(int x) [[edg::r_tpre(x > 1)]];
typedef void cb(int x) [[edg::r_tpre(x > 0)]];
struct S {};

#if TEST_NUMBER == 1
// A pointer: the contract comes second.
typedef int (*T1)(int);
typedef F *T1;
#elif TEST_NUMBER == 2
// A pointer: the contract comes first.
typedef F *T2;
typedef int (*T2)(int);
#elif TEST_NUMBER == 3
// A pointer to a pointer.
typedef F **T3;
typedef int (**T3)(int);
#elif TEST_NUMBER == 4
// An array of pointers.
typedef int (*T4[3])(int);
typedef F *T4[3];
#elif TEST_NUMBER == 5
// An array of unknown bound.
typedef F *T5[];
typedef int (*T5[])(int);
#elif TEST_NUMBER == 6
// A pointer to an array of pointers.
typedef int (*(*T6)[3])(int);
typedef F *(*T6)[3];
#elif TEST_NUMBER == 7
// A callback parameter.
typedef void T7(void (*f)(int));
typedef void T7(cb *f);
#elif TEST_NUMBER == 8
// A callback parameter, the other order.
typedef void T8(cb *f);
typedef void T8(void (*f)(int));
#elif TEST_NUMBER == 9
// A parameter of function type, which is adjusted.
typedef void T9(void (*f)(int));
typedef void T9(cb f);
#elif TEST_NUMBER == 10
// An array of callbacks as a parameter.
typedef void T10(void (*f[2])(int));
typedef void T10(cb *f[2]);
#elif TEST_NUMBER == 11
// The second parameter.
typedef void T11(cb *f, void (*g)(int));
typedef void T11(cb *f, cb *g);
#elif TEST_NUMBER == 12
// A function that returns a callback.
typedef void (*T12(void))(int);
typedef cb *T12(void);
#elif TEST_NUMBER == 13
// A pointer to such a function.
typedef cb *(*T13)(void);
typedef void (*(*T13)(void))(int);
#elif TEST_NUMBER == 14
// A const pointer.
typedef int (*const T14)(int);
typedef F *const T14;
#elif TEST_NUMBER == 15
// Both have contracts, which differ.
typedef F *T15;
typedef G *T15;
#elif TEST_NUMBER == 16
// Three declarations: the third differs from the first.
typedef F *T16;
typedef F *T16;
typedef int (*T16)(int);
#elif TEST_NUMBER == 17
// The same in a block.
void f() {
  typedef int (*T17)(int);
  typedef F *T17;
}
#elif TEST_NUMBER == 18
// The attributes of the two typedefs match, those of a parameter type do not.
typedef void T18(cb *f) [[edg::r_tpre(f != 0)]];
typedef void T18(void (*f)(int)) [[edg::r_tpre(f != 0)]];
#elif TEST_NUMBER == 19
// A reference.
typedef int (&T19)(int);
typedef F &T19;
#elif TEST_NUMBER == 20
// An rvalue reference.
typedef F &&T20;
typedef int (&&T20)(int);
#elif TEST_NUMBER == 21
// A pointer to member.
typedef int (S::*T21)(int);
typedef F S::*T21;
#elif TEST_NUMBER == 22
// Two pointers to member with other contracts.
typedef F S::*T22;
typedef G S::*T22;
#elif TEST_NUMBER == 23
// An alias-declaration first.
using T23 = int (*)(int);
typedef F *T23;
#elif TEST_NUMBER == 24
// An alias-declaration second.
typedef int (*T24)(int);
using T24 = F *;
#elif TEST_NUMBER == 25
// A namespace that is opened again.
namespace N25 { typedef F *T; }
namespace N25 { typedef int (*T)(int); }
#elif TEST_NUMBER == 26
// Class scope, where the redeclaration is also warned about.
struct C26 {
  typedef int (*T)(int);
  typedef F *T;
};
#elif TEST_NUMBER == 27
// With a using-declaration between.
namespace N27 { typedef int (*T27)(int); }
using N27::T27;
typedef F *T27;
#elif TEST_NUMBER == 28
// An alias template.
template<class P> using A28 = P *;
typedef int (*T28)(int);
typedef A28<F> T28;
#elif TEST_NUMBER == 29
// A decltype.
extern F *v29;
typedef decltype(v29) T29;
typedef int (*T29)(int);
#endif
