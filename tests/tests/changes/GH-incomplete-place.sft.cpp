//type:fn
//options_all:--c++20
//remark:[GH #?] A registered attribute that takes places of incomplete type (RAF_INCOMPLETE_PLACE_OPERANDS)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:16
//match_regex:(line 16: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 20: error: incomplete\s+type\s+"of_the_block"\s+is\s+not\s+allowed|line 26: error: incomplete\s+type\s+"S::I"\s+is\s+not\s+allowed|line 29: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 31: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 34: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 40: error: incomplete\s+type\s+"V<int>"\s+is\s+not\s+allowed|line 42: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 44: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 46: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 48: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 51: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 54: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 56: error: incomplete\s+type\s+"w"\s+is\s+not\s+allowed|line 62: error: attribute\s+"edg::r_place"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 69: error: attribute\s+"edg::r_place"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration)
//match_regex:^1 error detected
// 12/23/26  [GH #?]
//
// What is refused in C++ (see GH-incomplete-place-c): also templates and
// class template instances, lambdas, requires-expressions and other operands
// that are not the argument itself.
extern "C" bool owns(...) noexcept;
struct w;
#if TEST_NUMBER == 1
void f(w &r) [[edg::r_place(owns(r))]];
#elif TEST_NUMBER == 2
// A tag of a block.
void g() {
  struct L { void m(struct of_the_block *p) [[edg::r_place(owns(*p))]]; };
}
#elif TEST_NUMBER == 3
// A member class that is never completed.
struct S {
  struct I;
  void m(I *p) [[edg::r_place(owns(*p))]];
};
#elif TEST_NUMBER == 4
template <class T> void f(w *p, T) [[edg::r_place(owns(*p))]];
#elif TEST_NUMBER == 5
void f(auto, w *p) [[edg::r_place(owns(*p))]];
#elif TEST_NUMBER == 6
template <class T> struct C {
  void m(w *p) [[edg::r_place(owns(*p))]];
};
#elif TEST_NUMBER == 7
// An instance of a class template, which could be completed by an
// instantiation.
template <class T> struct V;
void f(V<int> *p) [[edg::r_place(owns(*p))]];
#elif TEST_NUMBER == 8
void f(w *p) [[edg::r_place([](w *q) { return owns(*q); }(p))]];
#elif TEST_NUMBER == 9
void f(w *p) [[edg::r_place(requires { owns(*p); })]];
#elif TEST_NUMBER == 10
void f(w *p) [[edg::r_place(sizeof(decltype(owns(*p))) > 0)]];
#elif TEST_NUMBER == 11
void f(w *p) [[edg::r_place(noexcept(owns(*p)))]];
#elif TEST_NUMBER == 12
// An xvalue.
void f(w *p) [[edg::r_place(owns(static_cast<w &&>(*p)))]];
#elif TEST_NUMBER == 13
// In C++ a conditional operator or a comma operator can be an lvalue.
void f(w *p, bool k) [[edg::r_place(owns(k ? *p : *p))]];
#elif TEST_NUMBER == 14
void f(w *p) [[edg::r_place(owns(((void)0, *p)))]];
#elif TEST_NUMBER == 15
struct S {
  void m(w *p, w *q) [[edg::r_place(owns(*p))]];
};
struct w {};
void S::m(w *p, w *q) [[edg::r_place(owns(*q))]] {}
#elif TEST_NUMBER == 16
// The folding of *this for an empty class after its completion makes a list
// that does not match the one in the class.
struct E {
  void m() [[edg::r_place(owns(*this))]];
};
void E::m() [[edg::r_place(owns(*this))]] {}
#endif
