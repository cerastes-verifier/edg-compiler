//type:fp
//options:--c11:--c23:--gcc --c11:--clang --c23
//remark:[GH #?] _Noreturn on a declaration with several function declarators
//match_regex:line 15: warning: missing return statement at end of non-void function "plain"
//match_regex:\A(?![\s\S]*line (?!15\b)\d+: (?:warning|error))
// 12/26/26  [GH #?]
//
// Every function declarator of a declaration with _Noreturn gets the property
// and the position of the specifier.  The front end crashed on the second
// declarator.

_Noreturn void f(void), g(void), h(void);
_Noreturn void d(void) { for (;;) {} }

int plain(void) { }                   // warning: control
/* Calls to these functions do not return: no warning for the missing return
   statements. */
int tf(void) { f(); }
int tg(void) { g(); }
int th(void) { h(); }
