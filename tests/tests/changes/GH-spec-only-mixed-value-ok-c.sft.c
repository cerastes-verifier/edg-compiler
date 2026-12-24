//type:fp
//options_all:--c23 --clang_version=210108
//remark:[GH #?] Calls of sets of overloadable functions in C with a spec-only one, and sets without one
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted in C.

struct Tag { int a; };

#if TEST_NUMBER == 1
// A call of a mixed set that selects a function of the program, and one in spec-only code.
__attribute__((overloadable)) int h(long x) { return 1; }
[[edg::r_ghost(void __attribute__((overloadable)) h(struct Tag t) { })]];
int f(void) {
  [[edg::r_ghost(h((struct Tag){ 0 }))]];
  return h(1L);
}
#elif TEST_NUMBER == 2
// A set of functions of the program.
__attribute__((overloadable)) int k(long x) { return 1; }
__attribute__((overloadable)) int k(struct Tag x) { return 2; }
int f(void) { return (k)(1L) + k((struct Tag){ 0 }); }
#endif
