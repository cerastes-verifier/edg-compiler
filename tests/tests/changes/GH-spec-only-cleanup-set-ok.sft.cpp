//type:fp
//options_all:--g++ --c++20 --instantiate=used
//remark:[GH #?] The "cleanup" attribute with a function of the program
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:1
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted: a function of the program, also where another name has spec-only functions.

struct Tag { };

#if TEST_NUMBER == 1
void h(int *p) { }
[[edg::r_ghost(void other(Tag t) { })]];
[[edg::r_ghost(void other(int *p) { })]];
void f() { int x __attribute__((cleanup(h))) = 1; (void)x; }
#endif
