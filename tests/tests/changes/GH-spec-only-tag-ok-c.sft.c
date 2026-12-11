//type:fp
//options_all:--c23
//remark:[GH #?] What stays accepted of the tags of spec-only code (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The C side of GH-spec-only-tag-ok.  In C a tag in the parameter of a function is in the scope of the prototype, so a
// lemma's parameter does not declare it for the code around: the tag that real code declares later is another type.

#if TEST_NUMBER == 1
// A tag in a lemma's parameter is of the lemma's prototype only.
[[edg::r_ghost(void lem1(struct T1 *q) { })]];
int f1(void) {
  struct T1 *p = 0;
  struct T1 { int a; };
  static_assert(_Generic(p, struct T1 *: 1, default: 2) == 1);
  return 0;
}
#elif TEST_NUMBER == 2
// Tags and enumerators in a lemma's body.
[[edg::r_ghost(void lem2(int n) {
  struct L2 { int a; };
  enum { LE2 = 5 };
  struct L2 l = { n + LE2 };
  struct Fresh2 *fp = 0;
})]];
int f2(void) {
  int LE2 = 1;
  return LE2;
}
#elif TEST_NUMBER == 3
// Tags declared before.
struct S3;
enum E3 { A3 = 1 };
struct D3 { int a; };
[[edg::r_ghost(void lem3(struct S3 *q, enum E3 e, struct D3 d) { })]];
int f3(void) {
  [[edg::r_ghost(unsigned long g3 = sizeof(struct S3 *) + sizeof(enum E3) + sizeof(struct D3))]];
  return A3;
}
#endif
