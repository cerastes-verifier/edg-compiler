//type:fp
//options_all:--c++20 --clang_version=210108 --no_defer_parse_function_templates --list_preprocessing_events
//remark:[GH #?] Attribute events: however the attribute is scanned
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:FUNCTION_PROTOTYPE_INSTANTIATION_DEFERRAL_ALLOWED 1
// 12/23/26  [GH #?]
// An attribute that is not registered raises its event however it is scanned: in a macro, in a template body, with
// the diagnostics suppressed (a lambda in a requires-expression is scanned twice), with its diagnostic suppressed
// by a pragma, from a system header (the program that reads the events decides by the file), and by a "using"
// prefix.  A GNU attribute and a standard one of the gnu namespace are told apart, [[assume(e)]] is an event like
// the others, and registered attributes raise none.
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: standard attribute nosuch::frommacro at line 17 column 1\npreprocessing event: standard attribute nosuch::uninstantiated at line 18 column 35\npreprocessing event: standard attribute nosuch::sfinae at line 19 column 49\npreprocessing event: standard attribute nosuch::sfinae at line 19 column 49\npreprocessing event: standard attribute nosuch::suppressed at line 22 column 3\npreprocessing event: standard attribute gnu::unused at line 24 column 14\npreprocessing event: standard attribute gnu::unused at line 25 column 10\npreprocessing event: GNU attribute unused at line 26 column 23\npreprocessing event: standard attribute assume at line 27 column 19\npreprocessing event: GNU attribute visibility at line 31 column 16\n(?![\s\S]*preprocessing event:)
//
#ifndef IN_HEADER
#define IN_HEADER
#define ATTR [[nosuch::frommacro]]
ATTR;
template<class T> void t(T x) { [[nosuch::uninstantiated]] ; }
template<class T> concept C = requires { [] { [[nosuch::sfinae]]; }; };
static_assert(!C<int> || C<int>);
#pragma diag_suppress 2803
[[nosuch::suppressed]];
[[using edg: r_fn]] void r1();
[[using gnu: unused]] int u1;
int u2 [[gnu::unused]] = 0;
int u3 __attribute__((unused)) = 0;
void f(int n) { [[assume(n > 0)]]; }
#include __FILE__
#else /* IN_HEADER */
#pragma GCC system_header
__attribute__((visibility("default"))) int in_header;
#endif /* IN_HEADER */
