//type:fn
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A using-declaration of a set with a spec-only function does not name the hidden friends in it
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:line 29: error:\s+function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 35: error:\s+function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 41: error:\s+function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 46: error:\s+function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 54: error:\s+function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 61: error:\s+function\s+"N::h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 74: error:\s+function\s+"(K::(I::)?)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 83: error:\s+function\s+"k(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// A using-declaration would make the friends of a set visible to normal lookup.  It leaves them out of a set with a
// spec-only function: the name in the scope with the using-declaration then denotes the spec-only function alone (the
// class of the same name aside), and every use of it is the error that the name can only be used in spec-only code.
// The program without the spec-only code has the class there and no function.  Every case has its own error at its
// own line.

struct Tag { };

namespace N {
  struct B { };
  struct h { char a[7]; constexpr h() : a() { } constexpr h(B) : a() { } };
  struct F : B { friend constexpr int h(const F &) { return 1; } };
  [[edg::r_ghost(void h(Tag t) { })]];
}

#if TEST_NUMBER == 1
// A call.
namespace M {
  using N::h;
  constexpr int g() { N::F f; return sizeof(h(f)); } //!re function\s+"N::h(\(.*\))?"\s+is\s+spec\-only
}
#elif TEST_NUMBER == 2
// A call in a template.
namespace M {
  using N::h;
  template <class T> constexpr int g(T t) { return sizeof(h(t)); } //!re function\s+"N::h(\(.*\))?"\s+is\s+spec\-only
}
static_assert(M::g(N::F()) > 0);
#elif TEST_NUMBER == 3
// A requires-expression: not a silent false (or true).
namespace M { using N::h; }
template <class T> constexpr int r(T t) { return requires { M::h(t); } ? 1 : 2; } //!re function\s+"N::h(\(.*\))?"\s+is\s+spec\-only
static_assert(r(1L) > 0);
#elif TEST_NUMBER == 4
// SFINAE.
namespace M { using N::h; }
template <class T> constexpr auto s(T t) -> decltype(M::h(t), 1) { return 1; } //!re function\s+"N::h(\(.*\))?"\s+is\s+spec\-only
constexpr int s(...) { return 2; }
static_assert(s(1L) > 0);
#elif TEST_NUMBER == 5
// A chain through a third namespace.
namespace M { using N::h; }
namespace M2 {
  using M::h;
  constexpr int g() { N::F f; return sizeof(h(f)); } //!re function\s+"N::h(\(.*\))?"\s+is\s+spec\-only
}
#elif TEST_NUMBER == 6
// In a block.
constexpr int g() {
  using N::h;
  N::F f;
  return sizeof(h(f)); //!re function\s+"N::h(\(.*\))?"\s+is\s+spec\-only
}
#elif TEST_NUMBER == 7
// The friend of a class of an inline namespace.
namespace K {
  inline namespace I {
    struct h { char a[7]; };
    struct F { friend constexpr int h(long) { return 1; } };
    [[edg::r_ghost(void h(Tag t) { })]];
  }
}
namespace M {
  using K::h;
  constexpr int g() { return h(1L); } //!re function\s+"(K::(I::)?)?h(\(.*\))?"\s+is\s+spec\-only
}
#elif TEST_NUMBER == 8
// The global scope.
struct k { char a[7]; };
struct G { friend constexpr int k(long) { return 1; } };
[[edg::r_ghost(void k(Tag t) { })]];
namespace M {
  using ::k;
  constexpr int g() { return k(1L); } //!re function\s+"k(\(.*\))?"\s+is\s+spec\-only
}
#endif
