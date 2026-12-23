//type:fn
//options_all:--c23
//remark:[GH #?] A typedef declared again in C with other attributes of a function type inside its type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:20
//match_regex:(line 21: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 25: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 29: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 33: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 37: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 41: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 45: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 49: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 53: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 57: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 61: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 65: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 69: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 73: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 77: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 82: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 87: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 92: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 97: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 102: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration)
// 12/23/26  [GH #?]
//
// A typedef keeps the type of its first declaration, so the registered
// attributes (RAF_TYPEDEF_FUNCTION_TYPE) of a function type anywhere inside
// the type of a later declaration would be lost: it is an error when they
// are not equivalent to those of the first.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int G(int x) [[edg::r_tpre(x > 1)]];
typedef void cb(int x) [[edg::r_tpre(x > 0)]];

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
// A typeof.
extern F *v19;
typedef int (*T19)(int);
typedef typeof(v19) T19;
#elif TEST_NUMBER == 20
// An empty parameter list, which is (void) in C23.
typedef int H(void) [[edg::r_tpre(1 > 0)]];
typedef int (*T20)();
typedef H *T20;
#endif
