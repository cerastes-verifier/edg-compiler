//type:fn
//options_all:--c23 --gcc --gnu_version=30300
//remark:[GH #?] A spec-only declaration after a block declaration of an incompatible type that is only warned about
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//match_regex:line 15: error:\s+function\s+"b1"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 17: error:\s+variable\s+"b2"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:line 19: error:\s+function\s+"b3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
//match_regex:^3 errors detected in the compilation
// 12/23/26  [GH #?]
//
// Emulating gcc before 3.4, a declaration in a block that has ended need not be compatible with a later one of the
// name: a spec-only declaration after it would be a second function or variable of the name.
//
void f1(void) { { extern int b1(int); } }
[[edg::r_ghost(void b1(int x) { })]]; //!re function\s+"b1"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
void f2(void) { { extern int b2; } }
[[edg::r_ghost(double b2 = 0)]]; //!re variable\s+"b2"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
void f3(void) { { extern int b3; } }
[[edg::r_ghost(void b3(int x) { })]]; //!re function\s+"b3"\s+was\s+declared\s+before:\s+spec\-only\s+code\s+cannot\s+redeclare\s+it
