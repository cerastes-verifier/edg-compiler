//type:fp
//options_all:--c++20
//remark:[GH #?] What stays accepted of the tags of spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// Spec-only code can name a tag that is declared before, and declare tags in the body of a function that it defines
// (the body is a scope of its own: real code does not see them).

template <class A, class B> constexpr bool same = false;
template <class A> constexpr bool same<A, A> = true;

#if TEST_NUMBER == 1
// Tags declared before.
struct S1;
union U1;
enum E1 : int;
struct D1 { int a; };
[[edg::r_ghost(void lem1(struct S1 *q, union U1 *u, enum E1 e, struct D1 d, D1 *p) { })]];
int f1() {
  [[edg::r_ghost(unsigned long g1 = sizeof(struct S1 *) + sizeof(union U1 *) + sizeof(struct D1))]];
  [[edg::r_ghost(lem1(nullptr, nullptr, (enum E1)0, D1{3}, nullptr))]];
  return 0;
}
#elif TEST_NUMBER == 2
// Tags declared in a lemma's body: real code declares the names itself.
[[edg::r_ghost(void lem2(int n) {
  struct T2 { int a; };
  union U2 { int a; };
  enum E2 { X2 = 3 };
  struct T2 t = { n };
  enum E2 e = X2;
  struct Fresh2 *fp = nullptr;
})]];
struct T2 *p2;
struct T2 { char c; };
struct Fresh2 { long l; };
static_assert(sizeof(T2) == 1);
int f2() {
  [[edg::r_ghost(lem2(1))]];
  int X2 = 0;
  return X2;
}
#elif TEST_NUMBER == 3
// A lemma in a namespace, tags declared before in the namespace.
namespace N3 {
  struct S3 { int a; };
  [[edg::r_ghost(int lem3(S3 *q, struct S3 *r) { return 0; })]];
}
int f3() {
  [[edg::r_ghost(int g3 = N3::lem3(nullptr, nullptr))]];
  return 0;
}
#elif TEST_NUMBER == 4
// Real code declares the tag after the lemma that does not name it: the tag is the real code's.
[[edg::r_ghost(void lem4(void *q) { })]];
namespace N4 {
  struct T4 *p;
  struct T4 { int a; };
  static_assert(same<decltype(p), T4 *>);
}
#endif
