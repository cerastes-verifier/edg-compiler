//type:fn
//options_all:--g++ --c++20 --instantiate=used
//remark:[GH #?] A block of spec-only code cannot declare a function or an extern variable
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:line 17: error:\s+variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 21: error:\s+variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 26: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 30: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 33: error:\s+variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 37: error:\s+variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 41: error:\s+variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 43: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// A declaration with linkage in a block of spec-only code (a lemma's body, a lambda in the argument of an attribute)
// declares an entity of the program: its alignment, "weak" or other attributes would change the declaration that
// follows in code, which another compiler does not see.  It is an error.  Every case has its own error at its line.



#if TEST_NUMBER == 1
[[edg::r_ghost(void l(int q) { extern int v; })]]; //!re variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration
#elif TEST_NUMBER == 2
// The alignment of the variable that code declares next.
[[edg::r_ghost(void l(int q) {
  extern __attribute__((aligned(64))) int v; //!re variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration
})]];
extern int v;
int a = __alignof__(v);
#elif TEST_NUMBER == 3
[[edg::r_ghost(void l(int q) { int f(int); })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 4
// A function of the program declared again, with an attribute that changes the code that calls it.
int real(int);
[[edg::r_ghost(void l(int q) { extern int real(int) __attribute__((weak)); })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 5
// In a nested block.
[[edg::r_ghost(void l(int q) { if (q) { extern int v; } })]]; //!re variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration
#elif TEST_NUMBER == 6
// In a lambda of a spec-only statement.
void g() {
  [[edg::r_ghost(int y = [] { extern int v; return 1; }())]]; //!re variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration
}
#elif TEST_NUMBER == 7
// In a lambda in the argument of a registered attribute.
void g(int x) [[edg::r_pre([] { extern int v; return true; }())]]; //!re variable\s+"v"\s+is\s+static,\s+thread\-local\s+or\s+extern:\s+a\s+spec\-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration
#elif TEST_NUMBER == 8
void g(int x) [[edg::r_pre([] { int f(int); return true; }())]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#endif
