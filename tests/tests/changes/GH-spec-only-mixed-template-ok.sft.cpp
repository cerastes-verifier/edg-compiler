//type:fp
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A template binds a set with one function of the program as the program without the spec-only code does
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:\A(?![\s\S]*error)
// 12/24/26  [GH #?]
//
// The name of a callee in a template definition is bound as it is found there.  A single function and a set differ
// when the expression is scanned again for an instantiation (a requires-expression, a signature): a set shows the
// functions of the name that are declared after the template.  Where the only other members of a set are spec-only
// functions, the program without them finds a single function, and that is what is bound: the values are those of
// that program.

struct Tag { };

#if TEST_NUMBER == 1
// A function declared after the template is not seen, in a requires-expression and in a signature.
constexpr int h(long *) { return 1; }
[[edg::r_ghost(void h(Tag t) { })]];
template <class T> constexpr bool r(T t) { return requires { h(t); }; }
template <class T> constexpr auto p(T t, int) -> decltype(h(t), 1) { return 1; }
template <class T> constexpr int p(T, long) { return 2; }
constexpr int h(double) { return 2; }
static_assert(!r(1.0));
static_assert(p(1.0, 0) == 2);
#elif TEST_NUMBER == 2
// A spec-only function that would be a better or an ambiguous one is not in the template's function.
constexpr int h(long) { return 1; }
[[edg::r_ghost(void h(unsigned long x) { })]];
[[edg::r_ghost(void h(int x) = delete)]];
template <class T> constexpr bool r(T t) { return requires { h(t); }; }
static_assert(r(1));
#elif TEST_NUMBER == 3
// Through a using-declaration, and the g++ extension that chooses a function by its worst conversion.
namespace N {
  constexpr int h(int, long) { return 1; }
  [[edg::r_ghost(void h(long x, int y) { })]];
}
template <class T> constexpr bool r(T t) {
  using N::h;
  return requires { h(t, t); };
}
static_assert(r(1));
#elif TEST_NUMBER == 4
// Through using-directives, and a function template as the one function.
namespace M { template <class T> constexpr int h(T *) { return 1; } }
namespace N { [[edg::r_ghost(void h(Tag t) { })]]; }
using namespace M;
using namespace N;
template <class T> constexpr bool r(T t) { return requires { h(t); }; }
template <class T> constexpr int h(T) { return 2; }
static_assert(!r(1));
static_assert(r((int *)nullptr));
#endif
