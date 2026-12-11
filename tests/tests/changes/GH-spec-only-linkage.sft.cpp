//type:fn
//options_all:--c++20
//remark:[GH #?] A linkage specification cannot be in spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:line 16: error:\s+a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code|line 19: error:\s+a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code|line 22: error:\s+a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code|line 26: error:\s+a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code|line 30: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables|line 33: error:\s+spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// A linkage specification without braces (extern "C" followed by one declaration) is not a declaration of variables
// or a function definition of the code: it was accepted and marked what it declares.  The braced form was refused
// already (the code must be a declaration of variables).  Every case has its own error at its own line.

#if TEST_NUMBER == 1
// A function definition.
[[edg::r_ghost(extern "C" void cg1(void) { })]]; //!re a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 2
// A variable.
[[edg::r_ghost(extern "C" int cv2 = 0)]]; //!re a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 3
// The C++ linkage.
[[edg::r_ghost(extern "C++" int cv3 = 0)]]; //!re a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 4
// In a namespace.
namespace N4 {
  [[edg::r_ghost(extern "C" int cv4 = 0)]]; //!re a\s+linkage\s+specification\s+cannot\s+be\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 5
// The braced form is refused as before.
[[edg::r_ghost(extern "C" { void cf5(void) { } })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables
#elif TEST_NUMBER == 6
// The braced form with nothing in it.
[[edg::r_ghost(extern "C" { })]]; //!re spec\-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables
#endif
