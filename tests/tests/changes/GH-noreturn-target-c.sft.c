//type:fp
//options:--gcc --c23:--clang --c23
//remark:[GH #?] [[gnu::noreturn]] on an entity that is not a function (C)
//match_regex:line 15: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 16: warning: attribute "gnu::noreturn" does not apply to non-function type "int \*"
//match_regex:line 17: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 18: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 19: warning: attribute "gnu::noreturn" does not apply to non-function type "int"
//match_regex:line 21: warning: missing return statement at end of non-void function "plain"
//match_regex:\A(?![\s\S]*line (?!(?:15|16|17|18|19|21)\b)\d+: (?:warning|error))
// 12/26/26  [GH #?]
//
// See GH-noreturn-target.

int k([[gnu::noreturn]] int a);                        // warning
unsigned long n = sizeof(int * [[gnu::noreturn]]);     // warning
[[gnu::noreturn]] int v;                               // warning
struct S0 { [[gnu::noreturn]] int m; };                // warning
[[gnu::noreturn]] typedef int T;                       // warning

int plain(void (*cb)(void)) { cb(); }                 // warning: control

int par([[gnu::noreturn]] void (*cb)(void)) { cb(); }
int par2(void (*cb [[gnu::noreturn]])(void)) { cb(); }
[[gnu::noreturn]] void (*gfp)(void);
int var(void) { gfp(); }
struct S { [[gnu::noreturn]] void (*m)(void); };
int fld(struct S s) { s.m(); }
[[gnu::noreturn]] typedef void (*F)(void);
int td(F f) { f(); }
