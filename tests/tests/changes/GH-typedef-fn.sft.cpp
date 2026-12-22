//type:fp
//options_all:--c++20 --instantiate=used --no_il_lowering --il_display
//remark:[GH #?] A registered attribute can describe the function type of a typedef
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:attributes:\s+file-scope attribute@X+\n(?:[^\n]*\n){0,6}kind:\s+tk_routine
//match_regex:syntactic_location:\s+post func\n(on_primary_declaration:\s+TRUE\n)?name:\s+file-scope other-text@X+: "r_tpre"
//match_regex:syntactic_location:\s+post func\n(on_primary_declaration:\s+TRUE\n)?name:\s+file-scope other-text@X+: "r_tany"
//match_regex:type:\s+file-scope type@X+: unsigned short\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+0
//match_regex:type:\s+file-scope type@X+: unsigned char \*\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+2\nparam_ref.levels_up:\s+0
//match_regex:type:\s+file-scope type@X+: signed char\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+0
// 12/21/26  [GH #?]
//
// A registered attribute with the flag RAF_TYPEDEF_FUNCTION_TYPE (the test
// attributes edg::r_tpre, edg::r_tpost and edg::r_tany have it) can be
// written after the parameter list of the function declarator of a typedef
// declaration at file or namespace scope whose declared type is that function
// type.  It is attached to the function type, with the parameters in scope in
// its arguments, and the recording shows it on the tk_routine entry.  A
// function declared with the typedef does not get the attributes (it is
// redeclared with a different one below, without an error).

typedef bool P0(unsigned short v) [[edg::r_tpre(v > 0)]];
typedef int P1(int x, unsigned char *p)
    [[edg::r_tpre(x > 0)]] [[edg::r_tpre(p != 0)]] [[edg::r_tany(x < 100)]];
typedef void P2(void) [[edg::r_tpre(true)]];
namespace N {
  typedef int P3(signed char c) [[edg::r_tpre(c > 0)]];
  namespace M { typedef int P3b(int m) [[edg::r_tpre(m > 0)]]; }
}
extern "C" typedef int P4(long l) [[edg::r_tpre(l > 0)]];
extern "C" {
  typedef int P4b(long long ll) [[edg::r_tpre(ll > 0)]];
}
int typedef P5(unsigned u) [[edg::r_tpre(u != 0u)]];
typedef int P6(char c, ...) [[edg::r_tpre(c != 0)]];
typedef auto P7(double d) [[edg::r_tpre(d > 0)]] -> int;
struct S { int v; };
typedef S P8(S s) [[edg::r_tpre(s.v > 0)]];
typedef int *P9(int *p) [[edg::r_tpre(p != 0)]];
typedef int P10(int x) noexcept [[edg::r_tpre(x > 0)]];
typedef int P11(int y) const [[edg::r_tpre(y > 0)]];

// On the declaration of a function the attribute is the function's, as for any
// entity-attached attribute.
int f(int x) [[edg::r_tpre(x > 0)]];
int f(int y) [[edg::r_tpre(y > 0)]];

// Uses of the typedefs.
P0 *pp;
typedef P0 Alias0;
using Alias1 = P0;
Alias1 *pa;
template<class T> struct W { T *p; };
W<P0> w;
void takes(P0 *cb, P1 cb2);
P2 declared_p2;
P0 declared_p0;
bool declared_p0(unsigned short v) [[edg::r_tpre(v > 1)]];
decltype(declared_p0) *dp;
