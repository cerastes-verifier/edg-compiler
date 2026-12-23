//type:fp
//options_all:--c++20
//remark:[GH #?] A typedef declared again with equivalent attributes of a function type inside its type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// The same attributes in another spelling are the same: the same typedef of
// the function type, an alias of it, or another typedef with equivalent
// attributes.  A type without them can be declared again as before, and a
// typedef in an inner block is another typedef.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int H(int y) [[edg::r_tpre(y > 0)]];
typedef F Alias;
typedef F *T1;
typedef F *T1;
typedef Alias *T1;
typedef H *T1;
typedef T1 T1;
typedef F **T2[3];
typedef H **T2[3];
typedef F *T3(H *f, T1 (*g)[2]);
typedef Alias *T3(F *f, H *(*g)[2]);
typedef int (*T4)(int);
typedef int (*T4)(int y);
typedef void T5(T4 *[2], int (**)(int));
typedef void T5(T4 *[], int (**)(int));
// A structure that points to itself and to a callback.
struct node { struct node *next; F *cb; };
typedef struct node *NP;
typedef struct node *NP;
typedef struct node *(*Walk)(struct node *, F *);
typedef struct node *(*Walk)(struct node *, H *);
// Not a redeclaration.
typedef int (*T6)(int);
void g(void) {
  typedef F *T6;
  T6 p = 0;
  (void)p;
}
struct S {};
typedef F S::*M;
typedef H S::*M;
typedef F &R;
using R = H &;
namespace N { typedef F *T7; }
using N::T7;
typedef H *T7;
template<class P> using A = P *;
typedef A<F> T8;
typedef H *T8;
template<class P> struct W {};
typedef W<F *> T9;
typedef W<F *> T9;
