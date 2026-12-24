//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A call of a set of functions with a spec-only one that selects a function of the program
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted: a call of a set with a spec-only function that selects a function of the program, in every
// form of lookup, the same value as in the program without the spec-only code; a template-id, which no spec-only
// function matches; spec-only code and registered attributes, which can call either.

struct Tag { };
namespace A { struct S { }; }

#if TEST_NUMBER == 1
// Unqualified, qualified, in a template and in a requires-expression.
namespace N {
  constexpr int h(long) { return 1; }
  [[edg::r_ghost(void h(Tag t) { })]];
}
using namespace N;
static_assert(h(1L) == 1);
static_assert(N::h(1L) == 1);
static_assert(::N::h(2) == 1);
template <class T> constexpr int f(T t) { return h(t); }
static_assert(f(1L) == 1);
template <class T> concept C = requires(T t) { h(t); };
static_assert(C<long>);
#elif TEST_NUMBER == 2
// A using-declaration, argument-dependent lookup, and a function of the program that is better than the spec-only one.
namespace N {
  constexpr int h(long) { return 1; }
  [[edg::r_ghost(void h(unsigned long x) { })]];
}
namespace A {
  constexpr int k(S) { return 3; }
  [[edg::r_ghost(void k(S s, int x) { })]];
}
constexpr int k(long) { return 4; }
constexpr int f() {
  using N::h;
  return h(1L) + k(A::S()) + k(5);
}
static_assert(f() == 8);
#elif TEST_NUMBER == 3
// A template-id: a spec-only function is not a template.
template <class T> constexpr int h(T) { return 1; }
[[edg::r_ghost(void h(long x) { })]];
static_assert(h<int>(1) == 1);
template <class T> constexpr bool r() { return requires { h<T>(T()); }; }
static_assert(r<long>());
template <class T> constexpr bool n() { return requires { h<T>(Tag()); }; }
static_assert(!n<int>());
#elif TEST_NUMBER == 4
// Spec-only code and registered attributes' arguments can call the set, whatever is selected.
constexpr int h(long) { return 1; }
[[edg::r_ghost(void h(Tag t) { })]];
[[edg::r_ghost(void user() { h(Tag()); h(1L); })]];
void f(int a) [[edg::r_pre(sizeof(h(Tag()), 1) > 0)]] {
  [[edg::r_ghost(h(Tag()))]];
  [[edg::r_ghost(h(a))]];
}
#endif
