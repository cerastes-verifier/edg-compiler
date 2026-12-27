//type:fp
//options:--g++ --c++11:--g++ --c++20:--clang --c++20
//remark:[GH #?] [[gnu::noreturn]] on an entity that is not a function
//match_regex:line 19: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 20: warning: attribute "gnu::noreturn" does not apply to non-function type "int \*"
//match_regex:line 21: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 22: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 23: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 25: warning: missing return statement at end of non-void function "plain"
//match_regex:\A(?![\s\S]*line (?!(?:19|20|21|22|23|25)\b)\d+: (?:warning|error))
// 12/26/26  [GH #?]
//
// A GNU attribute written in the standard syntax was handled as the standard
// [[noreturn]] when it appertained to something that is not a function: the
// front end read the entity as a routine.  On a parameter it crashed.  It is
// handled as the __attribute__ form: a warning, unless the entity has a
// function type or a pointer-to-function type, which then does not return.

int k([[gnu::noreturn]] int a);                        // warning
unsigned long n = sizeof(int * [[gnu::noreturn]]);     // warning
[[gnu::noreturn]] int v;                               // warning
struct S0 { [[gnu::noreturn]] int m; };                // warning
[[gnu::noreturn]] typedef int T;                       // warning

int plain(void (*cb)(void)) { cb(); }                 // warning: control

// Calls through these pointers do not return: no warning for the missing
// return statements of the functions that make them.
int par([[gnu::noreturn]] void (*cb)(void)) { cb(); }
int par2(void (*cb [[gnu::noreturn]])(void)) { cb(); }
[[gnu::noreturn]] void (*gfp)(void);
int var() { gfp(); }
struct S { [[gnu::noreturn]] void (*m)(void); };
int fld(S s) { s.m(); }
[[gnu::noreturn]] typedef void (*F)(void);
int td(F f) { f(); }
typedef void (*G)(void) [[gnu::noreturn]];
int td2(G f) { f(); }
