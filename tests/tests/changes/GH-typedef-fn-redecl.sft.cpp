//type:fp
//options_all:--c++20
//remark:[GH #?] A typedef of a function type declared again with equivalent attributes
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/21/26  [GH #?]
//
// A typedef can be declared again if the registered attributes of the
// function types are equivalent: the names of the parameters and of the result
// do not matter, and a declaration that names the typedef itself is the same
// type.

typedef int F(int x) [[edg::r_tpre(x > 0)]] [[edg::r_tpost(r, r > x)]];
typedef int F(int y) [[edg::r_tpre(y > 0)]] [[edg::r_tpost(q, q > y)]];
typedef F F;
using F = F;
typedef int F(int w) [[edg::r_tpre(w > 0)]] [[edg::r_tpost(s, s > w)]];
typedef F G;
typedef int G(int z) [[edg::r_tpre(z > 0)]] [[edg::r_tpost(r, r > z)]];
namespace N { typedef int H(int x) [[edg::r_tany(x > 0)]]; }
namespace N { typedef int H(int y) [[edg::r_tany(y > 0)]]; }
typedef int I(int);
typedef int I(int);
extern "C" { typedef void J(void) [[edg::r_tpre(true)]]; }
extern "C" typedef void J(void) [[edg::r_tpre(true)]];
F *pf;
