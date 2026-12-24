//type:fn
//options_all:--c++20 --clang_version=210108 --instantiate=used
//remark:[GH #?] A friend function declaration in a class of spec-only code is an error
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:line 19: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 23: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 26: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 29: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 32: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// A friend declaration in a local class of a block of spec-only code declares, or redeclares, a function of the
// program, so its attributes ("weak", say) would change the function that code names: it is an error, as a function
// declaration in such a block is.  Every case has its own error at its line.

int f(int);
struct S { static int m(int); };

#if TEST_NUMBER == 1
// A qualified friend in a local class of a lemma.
[[edg::r_ghost(void l(int q) { struct L { friend __attribute__((weak)) int ::f(int); }; })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
int a = __builtin_constant_p(&f != nullptr);
#elif TEST_NUMBER == 2
// An unqualified friend that a using-declaration lets the class find.
[[edg::r_ghost(void l(int q) { using ::f; struct L { friend __attribute__((weak)) int f(int); }; })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 3
// A member function of another class.
[[edg::r_ghost(void l(int q) { struct L { friend __attribute__((weak)) int S::m(int); }; })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 4
// A lambda of a spec-only variable's initializer.
[[edg::r_ghost(int z = [] { struct L { friend __attribute__((weak)) int ::f(int); }; return 1; }())]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#elif TEST_NUMBER == 5
// A lambda in the argument of a registered attribute.
void w() [[edg::r_pre([] { struct L { friend __attribute__((weak)) int ::f(int); }; return true; }())]] { } //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition
#endif
