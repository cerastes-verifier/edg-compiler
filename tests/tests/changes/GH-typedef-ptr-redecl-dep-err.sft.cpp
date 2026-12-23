//type:fn
//options_all:--c++20
//remark:[GH #?] A typedef of a dependent type declared again with attributes of a function type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:10
//match_regex:(line 21: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 27: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 33: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 39: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 45: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 51: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 57: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 63: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 69: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration|line 75: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+match\s+the\s+attributes\s+of\s+an\s+earlier\s+declaration)
// 12/23/26  [GH #?]
//
// Where the types of the two declarations cannot be walked in parallel, as
// when one depends on a template parameter, the attributes at the same
// places cannot be compared: it is an error if either type has any.

typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int G(int x) [[edg::r_tpre(x > 1)]];
template<class P, class Q> struct W {};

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
#endif
