//type:fn
//options_all:--c23 --clang_version=210108
//remark:[GH #?] A set of overloadable functions in C with a spec-only one
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:line 18: error:\s+function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 21: error:\s+function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 24: error:\s+function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 27: error:\s+function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 31: error:\s+function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// The same as GH-spec-only-mixed-value and -call in C, where "overloadable" functions make the sets.

struct Tag { int a; };
__attribute__((overloadable)) void h(long x) { }
[[edg::r_ghost(void __attribute__((overloadable)) h(struct Tag t) { })]];

#if TEST_NUMBER == 1
// An initializer with a target type.
void (*p)(long) = h; //!re function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 2
// The address.
void f(void) { auto p = &h; } //!re function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 3
// An unevaluated operand.
unsigned long n = sizeof(h); //!re function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 4
// A parenthesized callee (a limit).
void f(void) { (h)(1L); } //!re function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 5
// A call that selects no function.
struct Z { int z; };
void f(struct Z z) { h(z); } //!re function\s+"h(\(.*\))?[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#endif
