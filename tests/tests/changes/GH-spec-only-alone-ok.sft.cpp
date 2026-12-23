//type:fp
//options_all:--c++20 --instantiate=used --clang_version=210108
//remark:[GH #?] What is accepted beside an attribute-declaration with spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// The bare forms stay accepted: a macro that makes the attribute-declaration or the ghost statement, several in a
// row, an empty attribute, the "using" prefix, a braced linkage specification, a namespace, a label or a case label
// before a ghost statement (the attributes of a label are the label's, not the statement's), pragmas, and an
// attribute of the next declaration or statement.
#define GHOST_DECL(...) [[edg::r_ghost(__VA_ARGS__)]];
#define GHOST_STMT(...) [[edg::r_ghost(__VA_ARGS__)]]
GHOST_DECL(int m1 = 1)
GHOST_DECL(int m2 = 2)
static_assert(1, "");
[[edg::r_ghost(int f1 = 1)]];
[[edg::r_ghost(int f2 = 2)]];
[[]] [[edg::r_ghost(int f3 = 3)]];
[[edg::r_ghost(int f4 = 4), ]];
[[using edg: r_ghost(int f5 = 5)]];
[[edg::r_ghost(int f6 = 6)]] ; ;
[[maybe_unused]] int after = 0;
__attribute__((unused)) int after_gnu;
#pragma pack(4)
[[edg::r_ghost(int f7 = 7)]];
#pragma pack()
extern "C" {
  [[edg::r_ghost(int l1 = 1)]];
}
namespace N {
  [[edg::r_ghost(int n1 = 1)]];
}
void stmts(int n) {
  GHOST_STMT(int b1 = n);
  [[edg::r_ghost(int b2 = 2)]];
  [[edg::r_ghost(int b3 = 3)]];
  [[]] [[edg::r_ghost(int b4 = 4)]];
  [[using edg: r_ghost(int b5 = 5)]];
  [[edg::r_ghost(int b6 = 6), ]];
  [[edg::r_ghost(int b7 = 7)]] ; ;
  [[maybe_unused]] int after_stmt = n;
L1: [[edg::r_ghost(int b8 = 8)]];
  [[maybe_unused]] L2: [[edg::r_ghost(int b9 = 9)]];
  /* With its own ";", the attribute after a label is the label's. */
L3: __attribute__((unused)) ;
  [[edg::r_ghost(int b10 = 10)]];
  switch (n) {
  case 1:
    [[edg::r_ghost(int b11 = 11)]];
    break;
  default:
    [[edg::r_ghost(int b12 = 12)]];
    break;
  }
  {
    [[edg::r_ghost(int b13 = 13)]];
  }
  if (n) goto L1;
  if (n) goto L2;
  if (n) goto L3;
}
