//type:fn
//options:--c23 --clang_version=210108:--c23 --gcc:--c17 --gcc --gnu_version=140000:--c23 --gcc --gnu_version=30300
//remark:[GH #?] A spec-only declaration of a name that an implicit declaration holds is an error
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:line 21: error:\s+function\s+"b1"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 23: error:\s+function\s+"b2"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 25: error:\s+function\s+"b3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 27: error:\s+function\s+"b4"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 28: error:\s+function\s+"b5"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 30: error:\s+function\s+"b6"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 31: error:\s+function\s+"b7"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:^7 errors detected in the compilation
// 12/23/26  [GH #?]
//
// Where a call before any declaration is only a warning, it declares a real function implicitly.  A spec-only
// function or variable of the name, declared later, would be a second entity of the name: the calls made before
// name the implicit one.  The implicit declaration can be in a function, in an operand that is not evaluated, in
// the argument of an attribute, in spec-only code and in the declarator of the spec-only function itself.
//
int g1(void) { return b1(1); }
[[edg::r_ghost(void b1(int x) { })]]; //!re function\s+"b1"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
int g2(void) { return (int)sizeof(b2(1)); }
[[edg::r_ghost(void b2(int x) { })]]; //!re function\s+"b2"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
void g3(void) [[edg::r_pre(b3(1) == 0)]] { }
[[edg::r_ghost(void b3(int x) { })]]; //!re function\s+"b3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
[[edg::r_ghost(void a4(int x) { b4(x); })]];
[[edg::r_ghost(void b4(int x) { })]]; //!re function\s+"b4"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
[[edg::r_ghost(void b5(int a[sizeof(b5(1))]) { })]]; //!re function\s+"b5"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
int g6(int c) { if (0) return b6(1); return _Generic(c, int: 0, default: b7(1)); }
[[edg::r_ghost(static void b6(int x) { })]]; //!re function\s+"b6"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
[[edg::r_ghost(char b7(char x) { return x; })]]; //!re function\s+"b7"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
