//type:fn
//options_all:--c++20 --clang_version=210108 --instantiate=used
//remark:[GH #?] Spec-only code cannot have a generic lambda
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:line 16: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 21: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 24: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 27: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 31: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 35: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// The body of a generic lambda is scanned in a template scope, where the rules of spec-only code are not applied: an
// "extern" declaration there, say, changed the variable that code declares next.  Spec-only code cannot have a
// generic lambda.  Every case has its own error at its line.

#if TEST_NUMBER == 1
// In a lemma's body, not even called.
[[edg::r_ghost(void l(int q) { auto z = [](auto x) { extern __attribute__((aligned(64))) int v; }; })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
extern int v;
int a = __alignof__(v);
#elif TEST_NUMBER == 2
// Called.
[[edg::r_ghost(void l(int q) { [](auto x) { extern int v; }(1); })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 3
// A lambda in it.
[[edg::r_ghost(void l(int q) { [](auto x) { [] { extern int v; }(); }(1); })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 4
// The initializer of a spec-only variable.
[[edg::r_ghost(int z = [](auto x) { extern int v; return 1; }(1))]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 5
// A template parameter list, in a block.
void g() {
  [[edg::r_ghost(int z = []<class T>(T x) { return 1; }(1))]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
}
#elif TEST_NUMBER == 6
// The argument of an attribute of a function of spec-only code.
[[edg::r_ghost(void l(int q) [[edg::r_pre([](auto x) { return x > 0; }(q))]] { })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#endif
