//type:fp
//options:--c23:--c23 --clang_version=210000:--c23 --gnu_version=150000
//remark:[GH #?] A registered attribute can describe the function type of a typedef in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/21/26  [GH #?]
//
// The function type of a typedef can have registered attributes in C too: an
// empty parameter list is a prototype in C23.

typedef bool int_predicate(int x) [[edg::r_tpre(x > 0)]];
typedef int no_params() [[edg::r_tpre(1)]];
typedef void void_params(void) [[edg::r_tpre(1)]];
typedef int two(int x, int *p) [[edg::r_tpre(x > 0)]] [[edg::r_tany(p != 0)]];
struct S { int v; };
typedef struct S make_s(struct S s) [[edg::r_tpre(s.v > 0)]];

int_predicate *p0;
void takes(int_predicate *cb, two cb2);
int_predicate declared;
bool declared(int x) [[edg::r_tpre(x > 1)]];
