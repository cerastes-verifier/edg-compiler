//type:fp
//options_all:--c++20
//remark:[GH #?] What stays accepted around the spec-only operators
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// Spec-only code uses operators (the operators of the program and the built-in ones), and spec-only functions
// that are not operator functions stand beside operators of the program in a namespace.

namespace M { struct S { int v; constexpr operator int() const { return v; } }; }
constexpr int operator+(M::S a, M::S b) { return 100; }

#if TEST_NUMBER == 1
namespace N1 {
  [[edg::r_ghost(int g1 = M::S{1} + M::S{2})]];
  [[edg::r_ghost(void lem1(int n) { int k = n + 1; })]];
  constexpr int r = M::S{1} + M::S{2};
  static_assert(r == 100);
}
#elif TEST_NUMBER == 2
struct W2 { int v; };
constexpr W2 operator*(W2 a, W2 b) { return W2{a.v * b.v}; }
[[edg::r_ghost(void operator_names(W2 a) { W2 b = a * a; })]];
namespace N2 {
  [[edg::r_ghost(void plus_lemma(int a, int b) { int c = a + b; })]];
  constexpr W2 operator-(W2 a, W2 b) { return W2{a.v - b.v}; }
  constexpr W2 w = W2{3} * W2{2};
  static_assert(w.v == 6);
}
#endif
