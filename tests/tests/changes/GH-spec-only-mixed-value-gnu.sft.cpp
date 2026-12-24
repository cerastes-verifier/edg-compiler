//type:fn
//options_all:--g++ --c++20 --instantiate=used
//remark:[GH #?] A mixed set in the arguments of GNU attributes and built-in functions
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:line 19: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 25: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// The same as GH-spec-only-mixed-value in GNU C++.

struct Tag { };

#if TEST_NUMBER == 1
// The argument of the GNU "malloc" attribute.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

__attribute__((malloc(h))) void *alloc(); //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 2
// An argument of a built-in function.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];

void f() { auto q = __builtin_launder(&h); (void)q; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#endif
