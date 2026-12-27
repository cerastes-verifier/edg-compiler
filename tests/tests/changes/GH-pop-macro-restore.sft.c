//type:fp
//options:--c23 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--no_wrap_diagnostics
//remark:[GH #?] #pragma pop_macro restores a macro's definition and position
//cases:2
//match_regex:line 25: warning: incompatible redefinition of macro "PLAIN" \(declared at line 18\)
//match_regex:line 36: warning: incompatible redefinition of macro "GONE" \(declared at line 28\)
//match_regex:line 47: warning: incompatible redefinition of macro "FRESH" \(declared at line 39\)
//match_regex:line 59: warning: incompatible redefinition of macro "NESTED" \(declared at line 52\)
//match_regex:line 64: warning: incompatible redefinition of macro "NESTED" \(declared at line 50\)
//
// pop_macro restored the definition of a macro that had been redefined without
// an #undef, but not the position of its declaration, and it restored neither
// when the redefined macro was then undefined.
// 12/27/26  [GH #?]

// Redefined between the push and the pop.
#define PLAIN 1
#pragma push_macro("PLAIN")
#define PLAIN 2
#pragma pop_macro("PLAIN")
#if PLAIN != 1
#error PLAIN has the wrong definition
#endif
#define PLAIN 3

// Redefined and then undefined.
#define GONE 1
#pragma push_macro("GONE")
#define GONE 2
#undef GONE
#pragma pop_macro("GONE")
#if GONE != 1
#error GONE has the wrong definition
#endif
#define GONE 3

// Undefined and defined again, which makes another symbol.
#define FRESH 1
#pragma push_macro("FRESH")
#undef FRESH
#define FRESH 2
#pragma pop_macro("FRESH")
#if FRESH != 1
#error FRESH has the wrong definition
#endif
#define FRESH 3

// Nested pushes.
#define NESTED 1
#pragma push_macro("NESTED")
#define NESTED 2
#pragma push_macro("NESTED")
#define NESTED 3
#pragma pop_macro("NESTED")
#if NESTED != 2
#error NESTED has the wrong definition
#endif
#define NESTED 4
#pragma pop_macro("NESTED")
#if NESTED != 1
#error NESTED has the wrong definition
#endif
#define NESTED 5

// Not defined at the push.
#pragma push_macro("ABSENT")
#define ABSENT 1
#pragma pop_macro("ABSENT")
#ifdef ABSENT
#error ABSENT is defined
#endif
#define ABSENT 2
int x = PLAIN + GONE + FRESH + NESTED + ABSENT;
