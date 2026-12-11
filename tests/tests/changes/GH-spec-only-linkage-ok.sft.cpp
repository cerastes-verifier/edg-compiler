//type:fp
//options_all:--c++20
//remark:[GH #?] What stays accepted of the storage and the linkage of spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The storage classes of the code (an extern declaration of a variable that was not declared, a static function,
// an inline one) are not a linkage specification, and real code can still have its own.

#if TEST_NUMBER == 1
[[edg::r_ghost(extern int g1)]];
[[edg::r_ghost(static int lem1(int x) { return x; })]];
[[edg::r_ghost(inline int lem2(int x) { return x; })]];
#elif TEST_NUMBER == 2
extern "C" int real2(int x);
extern "C" {
  int real3(int x);
}
[[edg::r_ghost(int lem3(int x) { return x; })]];
extern "C" int real4(int x) { return x; }
#endif
