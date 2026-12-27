//type:fp
//options:--c11 --il_display:--c23 --il_display
//remark:[GH #?] _Noreturn on several function declarators: the IL
//match_regex:\A(?:[\s\S]*?does_not_return:\s+TRUE){4}
//match_regex:kind:\s+noreturn
// 12/26/26  [GH #?]
//
// See GH-noreturn-declarators.  Each of the four functions does not return.
// A definition records the position of the specifier in the routine entry;
// each declarator of the first declaration records it in its secondary
// declaration entry, where source sequence lists are generated.

_Noreturn void f(void), g(void), h(void);
_Noreturn void d(void) { for (;;) {} }
