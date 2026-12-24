//type:fn
//options_all:--g++ --c++20 --instantiate=used
//remark:[GH #?] The "cleanup" attribute cannot name a set of functions with a spec-only one
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:line 20: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 25: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 32: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// The "cleanup" attribute looks its name up itself.  A set of functions is not a cleanup routine: the attribute was
// dropped with a warning, so that the program without the spec-only code, where the name is one function, cleaned up
// and this one did not.  The name of a set that holds a spec-only function is the error.

struct Tag { };

#if TEST_NUMBER == 1
// One function of the program and a spec-only one.
void h(int *p) { }
[[edg::r_ghost(void h(Tag t) { })]];
void f() { int x __attribute__((cleanup(h))) = 1; (void)x; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 2
// Spec-only functions alone.
[[edg::r_ghost(void h(Tag t) { })]];
[[edg::r_ghost(void h(int *p) { })]];
void f() { int x __attribute__((cleanup(h))) = 1; (void)x; } //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 3
// Found through a using-directive.
namespace M { void h(int *p) { } }
namespace N { [[edg::r_ghost(void h(Tag t) { })]]; }
using namespace M;
using namespace N;
template <class T> void f() { T x __attribute__((cleanup(h))) = 1; (void)x; } //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
void g() { f<int>(); }
#endif
