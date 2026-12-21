//type:fp
//options_all:--c23
//remark:[GH #?] A typedef of a function type declared again with equivalent attributes in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/21/26  [GH #?]
//
// A typedef can be declared again in C with equivalent attributes of the
// function type.

typedef bool int_predicate(int x) [[edg::r_tpre(x > 0)]] [[edg::r_tpost(r, r || x < 9)]];
typedef bool int_predicate(int y) [[edg::r_tpre(y > 0)]] [[edg::r_tpost(s, s || y < 9)]];
typedef int_predicate int_predicate;
int_predicate *p;
