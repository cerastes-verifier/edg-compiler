//type:fn
//options_all:--c++20 --instantiate=used
//remark:[GH #?] A using-declaration cannot name spec-only entities alone where lookup goes on to a using-directive
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:10
//match_regex:line 23: error:\s+variable\s+"(N::)?gv"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 30: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 41: error:\s+function\s+"(N::)?g(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 48: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 58: error:\s+function\s+"(N::)?g(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 63: error:\s+function\s+"(K::)?g(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 70: error:\s+function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 81: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 89: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 95: error:\s+function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/24/26  [GH #?]
//
// A using-declaration that names only spec-only entities (friends that only argument-dependent lookup finds aside) of
// a namespace names something else in the program without the spec-only code where that namespace (or an inline
// namespace of it) has a using-directive: the lookup goes on to the nominated namespaces and can find another
// function there, which the program would then call.  It is the error that the name can only be used in spec-only
// code, though nothing uses the name.  Every case has its own error at its own line.

struct Tag { };
struct Tag2 { };

#if TEST_NUMBER == 1
// A variable, at file scope.
namespace P { int gv; }
namespace N { using namespace P; [[edg::r_ghost(int gv = 0)]]; }
using N::gv; //!re variable\s+"(N::)?gv"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 2
// A function, at file scope: the program without the spec-only code names P::h.
namespace P { constexpr int h(int) { return 1; } }
namespace N { using namespace P; [[edg::r_ghost(void h(Tag t) { })]]; }
namespace M {
  constexpr int h(double) { return 2; }
  using N::h; //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 3
// A set, in a namespace.
namespace P { }
namespace N {
  using namespace P;
  [[edg::r_ghost(void g(Tag t) { })]];
  [[edg::r_ghost(void g(Tag2 t) { })]];
}
namespace M {
  using N::g; //!re function\s+"(N::)?g(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 4
// In a block.
namespace P { constexpr int h(int) { return 1; } }
namespace N { using namespace P; [[edg::r_ghost(void h(Tag t) { })]]; }
void f() {
  using N::h; //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 5
// The second name of a list, with the using-directive in an inline namespace.
namespace P { void g(int) { } }
namespace N {
  inline namespace I { using namespace P; }
  void h(int) { }
  [[edg::r_ghost(void g(Tag t) { })]];
}
using N::h, N::g; //!re function\s+"(N::)?g(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 6
// Found through a using-directive of the named namespace.
namespace K { [[edg::r_ghost(void g(int t) { })]]; }
namespace N { using namespace K; }
using N::g; //!re function\s+"(K::)?g(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 7
// The global scope.
namespace P { constexpr int h(int) { return 1; } }
using namespace P;
[[edg::r_ghost(void h(Tag t) { })]];
namespace M {
  using ::h; //!re function\s+"h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 8
// A friend that only argument-dependent lookup finds is not a member there.
namespace P { constexpr int h(int) { return 1; } }
namespace N {
  using namespace P;
  [[edg::r_ghost(void h(Tag t) { })]];
  struct K { friend constexpr int h(K) { return 3; } };
}
namespace M {
  using N::h; //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 9
// The using-directive of an unnamed namespace.
namespace N {
  namespace { constexpr int h(int) { return 1; } }
  [[edg::r_ghost(void h(Tag t) { })]];
}
using N::h; //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#elif TEST_NUMBER == 10
// A namespace alias.
namespace P { constexpr int h(int) { return 1; } }
namespace N { using namespace P; [[edg::r_ghost(void h(Tag t) { })]]; }
namespace A = N;
using A::h; //!re function\s+"(N::)?h(\(.*\))?"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
#endif
