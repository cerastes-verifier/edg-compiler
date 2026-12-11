//type:fn
//options_all:--c++20 --clang_version=210108
//remark:[GH #?] Errors in spec-only code at file and namespace scope
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:18
//match_regex:(line 17: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 20: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 23: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 26: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 29: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 32: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 35: error:\s+expected\s+a\s+declaration|line 38: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 41: error:\s+extraneous\s+tokens\s+injected\s+after\s+declaration|line 45: error:\s+function\s+"lem10"\s+was\s+declared\s+before:\s+spec-only\s+code\s+cannot\s+redeclare\s+it|line 49: error:\s+variable\s+"v11"\s+was\s+declared\s+before:\s+spec-only\s+code\s+cannot\s+redeclare\s+it|line 52: error:\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+written\s+with\s+another\s+attribute\s+that\s+has\s+spec-only\s+code|line 55: error:\s+expected\s+a\s+declaration|line 58: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 61: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 64: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 67: error:\s+spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition|line 71: error:\s+attributes\s+ignored\s+here)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// The argument of an attribute whose signature is "(D)" is scanned where the attribute stands alone: an
// attribute-declaration at file or namespace scope.  It has to be one function definition or the declaration
// of one variable that was not declared before, and nothing else.  Every case has its own diagnostic at its
// own line.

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
#elif TEST_NUMBER == 14
// A using-directive.
[[edg::r_ghost(using namespace std)]];
#elif TEST_NUMBER == 15
// A namespace definition.
[[edg::r_ghost(namespace M14 { })]];
#elif TEST_NUMBER == 16
// A linkage specification.
[[edg::r_ghost(extern "C" { })]];
#elif TEST_NUMBER == 17
// A template.
[[edg::r_ghost(template <class T> void t16(T) { })]];
#elif TEST_NUMBER == 18
// In a class the attribute-declaration is not spec-only code.
struct S17 {
  [[edg::r_ghost(int m = 0)]];
};
#endif
