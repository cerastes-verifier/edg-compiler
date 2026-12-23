//type:fn
//options_all:--c++20
//remark:[GH #?] A typedef of a dependent type declared again with attributes of a function type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:11
//match_regex:(line 23: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+22\b|line 29: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+28\b|line 35: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+34\b|line 41: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+40\b|line 47: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+46\b|line 53: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+52\b|line 59: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+58\b|line 65: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+64\b|line 71: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+70\b|line 77: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+76\b|line 83: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration\s+the\s+other\s+declaration\s+is\s+at\s+line\s+82\b)
//match_regex:^1 error detected in the compilation of
// 12/23/26  [GH #?]
//
// Where the types of the two declarations cannot be walked in parallel, as
// when one depends on a template parameter, the attributes at the same
// places cannot be compared: it is an error if either type has any.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int G(int x) [[edg::r_tpre(x > 1)]];
template<class P, class Q> struct W {};
template<class P, class Q> class K {};

#if TEST_NUMBER == 1
// A template parameter, then a contract.
template<class U> void g() {
  typedef U T;
  typedef F *T;
}
#elif TEST_NUMBER == 2
// A contract, then a template parameter.
template<class U> void g() {
  typedef F *T;
  typedef U T;
}
#elif TEST_NUMBER == 3
// A parameter of a function type.
template<class U> void g() {
  typedef int (*T)(U);
  typedef int (*T)(F *);
}
#elif TEST_NUMBER == 4
// A result.
template<class U> void g() {
  typedef U (*T)();
  typedef F *(*T)();
}
#elif TEST_NUMBER == 5
// A pointer.
template<class U> void g() {
  typedef U *T;
  typedef F **T;
}
#elif TEST_NUMBER == 6
// A template argument.
template<class U> void g() {
  typedef U T;
  typedef W<U, F *> T;
}
#elif TEST_NUMBER == 7
// A member of a template parameter.
template<class U> void g() {
  typedef typename U::X T;
  typedef F *T;
}
#elif TEST_NUMBER == 8
// In a class template.
template<class U> struct C {
  typedef U T;
  typedef F *T;
};
#elif TEST_NUMBER == 9
// A parameter that only one list has.
template<class U> void g() {
  typedef void (*T)(U);
  typedef void (*T)(U, F *);
}
#elif TEST_NUMBER == 10
// Two specializations.
template<class U> void g() {
  typedef W<U, F *> T;
  typedef W<int, U> T;
}
#elif TEST_NUMBER == 11
// A class against a struct.
template<class U> void g() {
  typedef W<U, F *> T;
  typedef K<U, int> T;
}
#endif
