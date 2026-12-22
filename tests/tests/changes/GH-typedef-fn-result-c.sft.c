//type:fp
//options:--c23:--c23 --clang_version=210000:--c23 --gnu_version=150000
//remark:[GH #?] A registered attribute of a typedef's function type can name the result in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/21/26  [GH #?]
//
// The result of the function type of a typedef can be named in C.

typedef bool int_predicate(int x) [[edg::r_tpost(r, r || x < 9)]];
typedef int *id_t(int *p) [[edg::r_tpost(r, r == p)]];
struct S { int v; };
typedef struct S make_t(int y) [[edg::r_tpost(r, r.v == y)]];
int_predicate *p;
id_t *q;
make_t *m;
