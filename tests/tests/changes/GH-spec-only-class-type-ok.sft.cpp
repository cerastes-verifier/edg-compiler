//type:fp
//options_all:--c++20 --clang_version=210108
//remark:[GH #?] A spec-only variable can have a class type with a trivial destructor
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:5
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// What stays accepted: a class type without a destructor to call (an aggregate, a class with constructors that are
// declared only, with a body or a template, a defaulted destructor), an array of one, and a lemma with a parameter
// of such a type called with a ghost local and with a temporary.

#if TEST_NUMBER == 1
// Trivial classes (aggregates) and arrays of them are fine.
struct P { int a; int b; };
struct Q { P p; int c; };
[[edg::r_ghost(P gp = { 1, 2 })]];
[[edg::r_ghost(P ga[2] = { })]];
int f1(int x) {
  [[edg::r_ghost(P p = { x, 2 })]];
  [[edg::r_ghost(Q q = { { x, 1 }, 2 })]];
  [[edg::r_ghost(p.a = q.c)]];
  return x;
}
#elif TEST_NUMBER == 2
// A class like the one of a sequence of a verifier: constructors declared and never defined, a converting constructor,
// a template constructor with a constraint, members declared and never defined, no destructor of its own.
template <class U> inline constexpr bool is_seq_v = false;
template <class T> class seq;
template <class T> inline constexpr bool is_seq_v<seq<T>> = true;
template <class T>
class seq {
public:
  seq();
  template <class... U>
    requires (sizeof...(U) >= 1 && ((!is_seq_v<U> && !__is_pointer(U)) && ...))
  explicit seq(U... elems);
  seq(T (*)(struct seq_tag*));
  decltype(sizeof 0) size() const;
  T operator[](T) const;
  seq operator+(seq) const;
  bool operator==(seq) const;
};
[[edg::r_ghost(seq<int> gfile = seq<int>(1, 2))]];
namespace N { [[edg::r_ghost(seq<int> gns)]]; }
[[edg::r_ghost(void lem(seq<int> s, int n) { })]];
[[edg::r_ghost(void lem2(const seq<int>& s) { })]];
int f2(int x) {
  [[edg::r_ghost(seq<int> a)]];
  [[edg::r_ghost(seq<int> b = seq<int>())]];
  [[edg::r_ghost(seq<int> c = seq<int>(1, 2, 3))]];
  [[edg::r_ghost(seq<int> d = c)]];
  [[edg::r_ghost(c = d + b)]];
  [[edg::r_ghost(lem(c, 3))]];
  [[edg::r_ghost(lem(seq<int>(1, 2), 3))]];
  [[edg::r_ghost(lem2(c))]];
  for (int i = 0; i < 3; i++) {
    [[edg::r_ghost(seq<int> in = seq<int>(i))]];
    [[edg::r_ghost(lem(in, i))]];
    x += i;
  }
  return x;
}
#elif TEST_NUMBER == 3
// A constructor with a body, a defaulted destructor, a class with such a member.
struct C { C(int a) : x(a) { } int x; };
struct D { D() = default; ~D() = default; int y; };
struct W { C c; D d; W() : c(1) { } };
[[edg::r_ghost(C gc = C(3))]];
int f3(int x) {
  [[edg::r_ghost(C c = C(x))]];
  [[edg::r_ghost(D d)]];
  [[edg::r_ghost(W w)]];
  [[edg::r_ghost(C ca[2] = { C(1), C(2) })]];
  return x;
}
#elif TEST_NUMBER == 4
// A class with a virtual function but no destructor of its own (the destructor is trivial).
struct V { V(); virtual void vf(); int a; };
struct Z { V v; };
int f4(int x) {
  [[edg::r_ghost(V gv)]];
  [[edg::r_ghost(Z gz)]];
  return x;
}
#elif TEST_NUMBER == 5
// A class that is not complete where a pointer or a reference to it is the type of the variable, a pointer to a
// class with a destructor, and a class with a deleted copy constructor and a constructor.
struct E { ~E(); };
struct K { K(int); K(const K&) = delete; };
int f5(E* p, int x) {
  [[edg::r_ghost(E* q = p)]];
  [[edg::r_ghost(K k = K(x))]];
  return x;
}
#endif
