//type:fn
//options_all:--c23
//options:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108:--clang_version=210108
//remark:[GH #?] A registered attribute that takes places of incomplete type (RAF_INCOMPLETE_PLACE_OPERANDS)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:47
//match_regex:(line 32: error: incomplete\s+type\s+"struct\s+never"\s+is\s+not\s+allowed|line 36: error: incomplete\s+type\s+"struct\s+of_the_prototype"\s+is\s+not\s+allowed|line 40: error: incomplete\s+type\s+"union\s+never_u"\s+is\s+not\s+allowed|line 46: error: incomplete\s+type\s+"struct\s+of_the_block"\s+is\s+not\s+allowed|line 50: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 54: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 58: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 62: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 66: error: expression\s+must\s+be\s+a\s+pointer\s+to\s+a\s+complete\s+object\s+type|line 70: error: pointer\s+or\s+reference\s+to\s+incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 75: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 79: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 83: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 90: error: attribute\s+"edg::r_place"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 96: error: attribute\s+"edg::r_place"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 102: error: attribute\s+"edg::r_tplace"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 108: error: attribute\s+"edg::r_tplace"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 114: error: incomplete\s+type\s+"struct\s+never"\s+is\s+not\s+allowed|line 121: error: incomplete\s+type\s+"struct\s+never"\s+is\s+not\s+allowed|line 128: error: attribute\s+"edg::r_place_list"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 133: error: incomplete\s+type\s+"struct\s+never"\s+is\s+not\s+allowed|line 138: error: attribute\s+"edg::r_place_first"\s+did\s+not\s+appear\s+on\s+original\s+declaration|line 143: error: incomplete\s+type\s+"struct\s+never_outer"\s+is\s+not\s+allowed|line 152: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed)
//match_regex:^(1 error|2 errors) detected
// 12/23/26  [GH #?]
//
// What an attribute with the flag RAF_INCOMPLETE_PLACE_OPERANDS refuses in C:
// a type that is never completed, a place that is not an indirection passed to
// an ellipsis in the argument itself, and a list that differs from that of an
// earlier declaration, before or after the completion.  An attribute without
// the flag (edg::r_pre) refuses the incomplete type.  Where the case is not
// about a type that is never completed, "struct w" is completed, so that the
// error is the one at the place.  GH-incomplete-place-c-ok shows what is
// accepted.  Cases 1 to NCASES + 1 run in a clang mode, the rest in the default
// mode; the last of the clang cases is about clang's "overloadable".
_Bool owns(...);
struct w;
#define NCASES 23
#if TEST_NUMBER <= NCASES + 1
#define CASE TEST_NUMBER
#else
#define CASE (TEST_NUMBER - NCASES - 1)
#endif
#if CASE == 1
// The structure is never completed.
struct never;
void f(struct never *p)
    [[edg::r_place(owns(*p))]];
#elif CASE == 2
// A structure of the prototype of a declaration cannot be completed.
void f(struct of_the_prototype *p)
    [[edg::r_place(owns(*p))]];
#elif CASE == 3
// A union that is never completed.
union never_u;
typedef void callback(union never_u *p) [[edg::r_tplace(owns(*p))]];
#elif CASE == 4
// A structure of a block that is never completed.
void f(void)
{
  struct of_the_block *p = 0;
  [[edg::r_place(owns(*p))]];
}
#elif CASE == 5
// An attribute without the flag.
void f(struct w *p) [[edg::r_pre(owns(*p))]];
struct w { int n; };
#elif CASE == 6
// The operand of sizeof is not the argument itself.
void f(struct w *p) [[edg::r_place(sizeof(owns(*p)) > 0)]];
struct w { int n; };
#elif CASE == 7
// A conditional operator converts its operands itself.
void f(struct w *p, int k) [[edg::r_place(owns(k ? *p : *p))]];
struct w { int n; };
#elif CASE == 8
// So does the comma operator.
void f(struct w *p) [[edg::r_place(owns(((void)0, *p)))]];
struct w { int n; };
#elif CASE == 9
// Subscripting needs a complete type.
void f(struct w *p) [[edg::r_place(owns(p[0]))]];
struct w { int n; };
#elif CASE == 10
// So does a member.
void f(struct w *p) [[edg::r_place(p->n > 0)]];
struct w { int n; };
#elif CASE == 11
// A variable is not an indirection.
extern struct w v;
void f(void) [[edg::r_place(owns(v))]];
struct w { int n; };
#elif CASE == 12
// The operand of typeof is not the argument itself.
void f(struct w *p) [[edg::r_place(owns((typeof(owns(*p)))0))]];
struct w { int n; };
#elif CASE == 13
// Outside an attribute.
int f(struct w *p) { return owns(*p); }
struct w { int n; };
#elif CASE == 14
// Different before the completion, and after it.
void f(struct w *p, struct w *q) [[edg::r_place(owns(*p))]];
struct w { int n; };
void f(struct w *p, struct w *q)
    [[edg::r_place(owns(*q))]];
#elif CASE == 15
// The declaration after the completion comes first.
struct w { int n; };
void f(struct w *p, struct w *q) [[edg::r_place(owns(*p))]];
void f(struct w *p, struct w *q)
    [[edg::r_place(owns(*q))]];
#elif CASE == 16
// A typedef, before and after the completion.
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*p))]];
struct w { int n; };
typedef void t(struct w *p, struct w *q)
    [[edg::r_tplace(owns(*q))]];
#elif CASE == 17
// A typedef declared twice before the completion.
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*p))]];
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*p))]];
struct w { int n; };
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*q))]];
#elif CASE == 18
// A list of operands, the second of a type that is never completed.
struct never;
void f(struct w *p, struct never *q)
    [[edg::r_place_list(owns(*p),
                        owns(*q))]];
struct w { int n; };
#elif CASE == 19
// A list of operands before a loop.
struct never;
void f(struct never *p)
{
  [[edg::r_place_list(owns(*p))]] for (;;) {}
}
#elif CASE == 20
// A list of operands that differs after the completion.
void f(struct w *p, struct w *q) [[edg::r_place_list(owns(*p), owns(*q))]];
struct w { int n; };
void f(struct w *p, struct w *q)
    [[edg::r_place_list(owns(*p), owns(*p))]];
#elif CASE == 21
// With RAF_FIRST_DECLARATION, a type that is never completed.
struct never;
void f(struct never *p)
    [[edg::r_place_first(owns(*p))]];
#elif CASE == 22
// With RAF_FIRST_DECLARATION, the attribute on a later declaration only.
void f(struct w *p);
void f(struct w *p)
    [[edg::r_place_first(owns(*p))]];
struct w { int n; };
#elif CASE == 23
// A tag of a nested block of the body is another structure.
void f(struct never_outer *p)
    [[edg::r_place(owns(*p))]]
{
  { struct never_outer { int n; }; }
}
#elif CASE == 24
// With clang's "overloadable", a function that takes the structure by value,
// declared before the completion, is chosen and needs the complete type.
_Bool pred(...) __attribute__((overloadable));
_Bool pred(struct w) __attribute__((overloadable));
void f(struct w *p) [[edg::r_place(pred(*p))]];
struct w { int n; };
#endif
