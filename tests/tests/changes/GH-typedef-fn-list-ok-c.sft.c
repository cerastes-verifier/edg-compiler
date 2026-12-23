//type:fp
//options_all:--c23
//remark:[GH #?] A list of typedef declarators of a function type with attributes in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// A typedef with an attribute of its function type is declared alone; a list
// can name it.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef F *p, *q[2], *g(int);
p a;
q b;
g *c;
