//type:fn
//options_all:--c23
//remark:[GH #?] Errors in spec-only code at file scope in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:13
//match_regex:(line 14: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 17: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 20: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 23: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 26: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 29: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 32: error:\s+expected\s+a\s+declaration|line 35: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 38: error:\s+extraneous\s+tokens\s+injected\s+after\s+declaration|line 42: error:\s+function\s+"lem10"\s+was\s+declared\s+before:\s+spec-only\s+code\s+cannot\s+redeclare\s+it|line 46: error:\s+variable\s+"v11"\s+was\s+declared\s+before:\s+spec-only\s+code\s+cannot\s+redeclare\s+it|line 49: error:\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+written\s+with\s+another\s+attribute\s+that\s+has\s+spec-only\s+code|line 52: error:\s+expected\s+a\s+declaration)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// The same as GH-spec-only-file in C23, where the attribute-declaration at file scope is new.

#if TEST_NUMBER == 1
// A typedef is not a declaration of variables.
[[edg::r_ghost(typedef int T1)]];
#elif TEST_NUMBER == 2
// A class definition, with a variable declared by the same declaration.
[[edg::r_ghost(struct S2 { int a; } s2 = { 1 })]];
#elif TEST_NUMBER == 3
// An enumeration definition, with a variable declared by the same declaration.
[[edg::r_ghost(enum E3 { A3 } e3 = A3)]];
#elif TEST_NUMBER == 4
// A class definition.
[[edg::r_ghost(struct S4 { int a; })]];
#elif TEST_NUMBER == 5
// Two declarators.
[[edg::r_ghost(int a5 = 1, b5 = 2)]];
#elif TEST_NUMBER == 6
// A declaration of a function without its definition.
[[edg::r_ghost(void lem6(int))]];
#elif TEST_NUMBER == 7
// An expression is not a declaration at file scope.
[[edg::r_ghost(1 + 2)]];
#elif TEST_NUMBER == 8
// A static assertion.
[[edg::r_ghost(static_assert(1))]];
#elif TEST_NUMBER == 9
// Two declarations.
[[edg::r_ghost(int a9 = 1; int b9 = 2)]];
#elif TEST_NUMBER == 10
// A function declared before: the code does not redeclare it.
void lem10(int);
[[edg::r_ghost(void lem10(int n) { })]];
#elif TEST_NUMBER == 11
// A variable declared before: the code does not redeclare it.
extern int v11;
[[edg::r_ghost(int v11 = 1)]];
#elif TEST_NUMBER == 12
// Two attributes that have spec-only code on one attribute-declaration.
[[edg::r_ghost(int a12), edg::r_ghost(int b12)]];
#elif TEST_NUMBER == 13
// No tokens.
[[edg::r_ghost()]];
#endif
