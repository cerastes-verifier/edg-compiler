//type:fn
//options_all:--c23
//remark:[GH #?] A registered attribute that takes places of incomplete type (RAF_INCOMPLETE_PLACE_OPERANDS)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:17
//match_regex:(line 22: error: incomplete\s+type\s+"struct\s+never"\s+is\s+not\s+allowed|line 26: error: incomplete\s+type\s+"struct\s+of_the_prototype"\s+is\s+not\s+allowed|line 29: error: incomplete\s+type\s+"union\s+never_u"\s+is\s+not\s+allowed|line 34: error: incomplete\s+type\s+"struct\s+of_the_block"\s+is\s+not\s+allowed|line 38: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 41: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 44: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 47: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 50: error: expression\s+must\s+be\s+a\s+pointer\s+to\s+a\s+complete\s+object\s+type|line 53: error: pointer\s+or\s+reference\s+to\s+incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 57: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 60: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 63: error: incomplete\s+type\s+"struct\s+w"\s+is\s+not\s+allowed|line 69: error: attribute\s+"edg::r_place"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 75: error: attribute\s+"edg::r_place"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 80: error: attribute\s+"edg::r_tplace"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 85: error: attribute\s+"edg::r_tplace"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration)
//match_regex:^(1 error|2 errors) detected
// 12/23/26  [GH #?]
//
// What an attribute with the flag RAF_INCOMPLETE_PLACE_OPERANDS refuses: a
// type that is never completed, a place that is not an indirection passed to
// an ellipsis in the argument itself, and a list that differs from that of an
// earlier declaration, before or after the completion.  An attribute without
// the flag (edg::r_pre) refuses the incomplete type.  GH-incomplete-place-c-ok
// shows what is accepted.
_Bool owns(...);
struct w;
#if TEST_NUMBER == 1
// The structure is never completed.
struct never;
void f(struct never *p)
    [[edg::r_place(owns(*p))]];
#elif TEST_NUMBER == 2
// A structure of the prototype itself cannot be completed.
void f(struct of_the_prototype *p)
    [[edg::r_place(owns(*p))]];
#elif TEST_NUMBER == 3
union never_u;
typedef void callback(union never_u *p) [[edg::r_tplace(owns(*p))]];
#elif TEST_NUMBER == 4
void f(void)
{
  struct of_the_block *p = 0;
  [[edg::r_place(owns(*p))]];
}
#elif TEST_NUMBER == 5
// An attribute without the flag.
void f(struct w *p) [[edg::r_pre(owns(*p))]];
#elif TEST_NUMBER == 6
// The operand of sizeof is not the argument itself.
void f(struct w *p) [[edg::r_place(sizeof(owns(*p)) > 0)]];
#elif TEST_NUMBER == 7
// A conditional operator converts its operands itself.
void f(struct w *p, int k) [[edg::r_place(owns(k ? *p : *p))]];
#elif TEST_NUMBER == 8
// So does the comma operator.
void f(struct w *p) [[edg::r_place(owns(((void)0, *p)))]];
#elif TEST_NUMBER == 9
// Subscripting needs a complete type.
void f(struct w *p) [[edg::r_place(owns(p[0]))]];
#elif TEST_NUMBER == 10
// So does a member.
void f(struct w *p) [[edg::r_place(p->n > 0)]];
#elif TEST_NUMBER == 11
// A variable is not an indirection.
extern struct w v;
void f(void) [[edg::r_place(owns(v))]];
#elif TEST_NUMBER == 12
// The operand of typeof is not the argument itself.
void f(struct w *p) [[edg::r_place(owns((typeof(owns(*p)))0))]];
#elif TEST_NUMBER == 13
// Outside an attribute.
int f(struct w *p) { return owns(*p); }
#elif TEST_NUMBER == 14
// Different before the completion, and after it.
void f(struct w *p, struct w *q) [[edg::r_place(owns(*p))]];
struct w { int n; };
void f(struct w *p, struct w *q)
    [[edg::r_place(owns(*q))]];
#elif TEST_NUMBER == 15
// The declaration after the completion comes first.
struct w { int n; };
void f(struct w *p, struct w *q) [[edg::r_place(owns(*p))]];
void f(struct w *p, struct w *q)
    [[edg::r_place(owns(*q))]];
#elif TEST_NUMBER == 16
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*p))]];
struct w { int n; };
typedef void t(struct w *p, struct w *q)
    [[edg::r_tplace(owns(*q))]];
#elif TEST_NUMBER == 17
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*p))]];
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*p))]];
struct w { int n; };
typedef void t(struct w *p, struct w *q) [[edg::r_tplace(owns(*q))]];
#endif
