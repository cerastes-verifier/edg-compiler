//type:fp
//options_all:--c++20 --clang_version=210108 --instantiate=used
//remark:[GH #?] Friends that only argument-dependent lookup finds in a namespace with a spec-only function of their name
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// What stays accepted when a namespace has a spec-only function and a friend of the same name: a call from outside the
// namespace, where the friend is selected and the spec-only function, which argument-dependent lookup finds too, is
// not; and a template that calls a name which the friends of other namespaces and a set of the global scope have.

struct Tag { };

#if TEST_NUMBER == 1
// Friend and spec-only function with no use of the name inside the namespace.
namespace N {
  struct K { friend constexpr int h(K) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
}
static_assert(h(N::K()) == 1);
template <class T> constexpr bool r(T t) { return requires { h(t); }; }
static_assert(r(N::K()));
#elif TEST_NUMBER == 2
// A set of the global scope with a friend in it (the friend keeps the set a set in a template).
constexpr int h(long *) { return 1; }
[[edg::r_ghost(void h(Tag t) { })]];
struct K { friend constexpr int h(K) { return 2; } };
template <class T> constexpr bool r(T t) { return requires { h(t); }; }
constexpr int h(double) { return 3; }
static_assert(r(1.0));    // The front end shows later functions of a set here, with and without the spec-only code.
static_assert(r(K()));
#elif TEST_NUMBER == 3
// Template bodies that are scanned late: a function of the program before the template and one after it.
constexpr int h(long) { return 1; }
[[edg::r_ghost(void h(Tag t) { })]];
template <class T> constexpr int g(T t) { return h(t); }
constexpr int h(double) { return 2; }
static_assert(g(1L) == 1);
#endif
