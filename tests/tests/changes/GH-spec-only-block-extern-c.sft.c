//type:fn
//options_all:--gcc --c23
//remark:[GH #?] A block of spec-only code cannot declare a function or an extern variable (C)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:line 17: error:\s+variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 22: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 25: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// A declaration with linkage in the body of a spec-only function declares an entity of the program, whose attributes
// would change the declaration that follows in code.  It is an error.  Every case has its own error at its line.



#if TEST_NUMBER == 1
[[edg::r_ghost(void l(int q) {
  extern alignas(64) int v; //!re variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration
})]];
extern int v;
int a = alignof(v);
#elif TEST_NUMBER == 2
[[edg::r_ghost(void l(int q) { int f(int); })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 3
int real(int);
[[edg::r_ghost(void l(int q) { { extern int real(int) __attribute__((weak)); } })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#endif
