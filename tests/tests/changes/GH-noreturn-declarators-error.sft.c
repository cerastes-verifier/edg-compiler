//type:fn
//options:--c11:--c23
//remark:[GH #?] _Noreturn with a declarator that is not a function: one error
//match_regex:line 15: error: _Noreturn is not allowed here
//match_regex:line 16: error: _Noreturn is not allowed here
//match_regex:line 17: error: _Noreturn is not allowed here
//match_regex:3 errors detected
//match_regex:\A(?![\s\S]*line (\d+): error[\s\S]*line \1: error)
// 12/26/26  [GH #?]
//
// A declarator of a declaration with _Noreturn that does not declare a
// function is an error, issued once for the declaration.  The front end
// crashed on the second declarator.

_Noreturn void f(void), *p;           // error
_Noreturn int a, b, c;                // error
_Noreturn void *q, g(void);           // error
