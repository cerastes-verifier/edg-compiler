//type:fp
//options:--c23:--c23 --gnu_version=150000:--c23 --clang_version=210108
//remark:[GH #?] A registered attribute that takes places of incomplete type (RAF_INCOMPLETE_PLACE_OPERANDS)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// In the argument of an attribute with the flag RAF_INCOMPLETE_PLACE_OPERANDS
// (the test attributes edg::r_place, edg::r_tplace, edg::r_place_post,
// edg::r_place_list and edg::r_place_first), an indirection of a structure or
// union type that is completed later can be passed to an ellipsis.
// GH-incomplete-place-c shows what is refused.
_Bool owns(...);
struct w;
// Functions and typedefs.
void f(struct w *p) [[edg::r_place(owns(*p))]];
typedef void callback(struct w *p) [[edg::r_tplace(owns(*p))]];
// Under operators, in nested calls, through longer places and with qualifiers.
void g(struct w *p, int k)
    [[edg::r_place(!owns(*p) && (k ? owns((*p)) : 0) && owns(owns(*p), 1))]];
void h(struct w **pp, void *v)
    [[edg::r_place(owns(**pp) && owns(*(struct w *)v))]];
void i(const struct w *c, volatile struct w *v, const volatile struct w *cv)
    [[edg::r_place(owns(*c) && owns(*v) && owns(*cv))]];
void j(_Atomic struct w *a, struct w *restrict r)
    [[edg::r_place(owns(*a) && owns(*r))]];
// The result of the function.
struct w *k(void) [[edg::r_place_post(res, owns(*res))]];
// A union.
union u;
void l(union u *p) [[edg::r_place(owns(*p))]];
// Redeclared before the completion, and after it (below).
void m(struct w *p) [[edg::r_place(owns(*p))]];
void m(struct w *q) [[edg::r_place(owns(*q))]];
typedef void callback(struct w *q) [[edg::r_tplace(owns(*q))]];
// A statement, with a structure of the block that is completed later in it.
void n(struct w *p)
{
  [[edg::r_place(owns(*p))]];
  struct local *q = 0;
  [[edg::r_place(owns(*q))]];
  struct local { int n; };
}
// A list of expressions, on a function and on a loop (the targets "r|s:+i!").
void o(struct w *p, struct w *q) [[edg::r_place_list(owns(*p), owns(*q))]];
void q(struct w *p)
{
  [[edg::r_place_list(owns(*p), owns(*p))]] for (;;) {}
}
// With RAF_FIRST_DECLARATION: on the first declaration, and left out or
// repeated later (below).
void r(struct w *p) [[edg::r_place_first(owns(*p))]];
void s(struct w *p) [[edg::r_place_first(owns(*p))]];
// A tag that the parameter list of a definition declares can be completed in
// the body: it is one structure.
void t(struct in_body *p) [[edg::r_place(owns(*p))]] { struct in_body { int n; }; }
void u(struct in_body_object *p) [[edg::r_place(owns(*p))]]
{
  struct in_body_object { int n; } x = *p;
  (void)x;
}
#if defined(__GNUC__) || defined(__clang__)
// A structure that is completed with no members (a GNU C extension).
struct e;
void v(struct e *p) [[edg::r_place(owns(*p))]];
struct e {};
void v(struct e *p) [[edg::r_place(owns(*p))]] {}
#endif
#ifdef __clang__
// With "overloadable", the ellipsis is chosen before and after the completion.
_Bool pred(...) __attribute__((overloadable));
_Bool pred(struct w *) __attribute__((overloadable));
void x(struct w *p) [[edg::r_place(pred(*p))]];
#endif
struct w { callback *c; int n; };
union u { int n; };
void o(struct w *p, struct w *q) [[edg::r_place_list(owns(*p), owns(*q))]] {}
void r(struct w *p) {}
void s(struct w *p) [[edg::r_place_first(owns(*p))]] {}
#ifdef __clang__
void x(struct w *p) [[edg::r_place(pred(*p))]] {}
#endif
void m(struct w *p) [[edg::r_place(owns(*p))]] { }
typedef void callback(struct w *p) [[edg::r_tplace(owns(*p))]];
void f(struct w *p) [[edg::r_place(owns(*p))]] { }
