//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] The values of sets of functions without a spec-only one, and of sets in spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted: a set without a spec-only function used in any way; a mixed set in spec-only code and in the
// arguments of registered attributes; an explicit template argument list, which no spec-only function matches; and a
// template that names a single function, which a spec-only function declared after it does not reach.

struct Tag { };

#if TEST_NUMBER == 1
// Sets of functions of the program as values.
constexpr int h(long) { return 1; }
constexpr int h(double) { return 2; }
typedef int (*F)(long);
constexpr F p = h;
constexpr F q = &h;
static_assert(p(1) == 1 && q(1) == 1 && (h)(1L) == 1 && (&h)(1L) == 1);
constexpr int take(F f) { return f(1); }
static_assert(take(h) == 1 && take((h)) == 1);
template <class T> constexpr bool r() { return requires { static_cast<int (*)(T)>(h); }; }
static_assert(r<long>() && !r<int>());
[[edg::r_ghost(void other(Tag t) { })]];
#elif TEST_NUMBER == 2
// A mixed set in spec-only code and in the argument of an attribute.
void h(long) { }
[[edg::r_ghost(void h(Tag t) { })]];
[[edg::r_ghost(void (*gp)(long) = h)]];
void f() [[edg::r_pre(static_cast<void (*)(long)>(h) != nullptr)]] {
  [[edg::r_ghost(void (*q)(Tag) = &h)]];
  [[edg::r_ghost((h)(1L))]];
}
#elif TEST_NUMBER == 3
// A template-id.
template <class T> constexpr int h(T) { return 1; }
[[edg::r_ghost(void h(Tag t) { })]];
constexpr int (*p)(int) = &h<int>;
static_assert(p(0) == 1 && (h<int>)(0) == 1);
#elif TEST_NUMBER == 4
// A single function, and a spec-only function of the name declared after the template that names it.
constexpr int h(long *) { return 1; }
template <class A, class T> constexpr int g(int (*)(A *), T) { return 1; }
template <class T> constexpr bool r(T t) { return requires { g(h, t); }; }
[[edg::r_ghost(void h(int *x) { })]];
static_assert(r(1));
#elif TEST_NUMBER == 5
// The name that "(" follows after the macros are expanded is a callee.
constexpr int h(long) { return 1; }
[[edg::r_ghost(void h(Tag t) { })]];
#define M 0 + h
#define ID(x) x
static_assert(M (1L) == 1);
static_assert(ID(h)(1L) == 1);
#endif
