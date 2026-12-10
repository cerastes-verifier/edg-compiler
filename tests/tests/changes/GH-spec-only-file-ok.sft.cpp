//type:fp
//options_all:--c++20 --no_il_lowering --il_display
//remark:[GH #?] Spec-only code at file and namespace scope
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:^  name:\s+file-scope id-name@X+: "lemma"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+file-scope id-name@X+: "gv"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "real"\n(  .+\n)*?  attributes:\s+NULL\nnext:
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "lemma"\n  decl_position\.seq:\s+24\n  decl_position\.column:\s+21\n
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "gv"\n  decl_position\.seq:\s+25\n  decl_position\.column:\s+20\n
//match_regex:^kind:\s+registered\nnext:\s+NULL\nfamily:\s+std\nsyntactic_location:\s+prefix\nname:\s+file-scope other-text@X+: "r_ghost"\nnamespace_name:\s+file-scope other-text@X+: "edg"
//match_regex:^  name:\s+file-scope id-name@X+: "nv"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+file-scope id-name@X+: "nlem"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+file-scope id-name@X+: "clem"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "nv"\n  decl_position\.seq:\s+28\n  decl_position\.column:\s+22\n
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "nlem"\n  decl_position\.seq:\s+29\n  decl_position\.column:\s+23\n
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "clem"\n  decl_position\.seq:\s+32\n  decl_position\.column:\s+23\n
// 12/10/26  [GH #?]
//
// What the argument of a spec-only attribute declares at file scope is the ordinary function or variable it is
// (a lemma, a ghost variable), at the position of its own name, with a copy of the attribute on it; an
// ordinary variable has none. The same in a namespace and in a linkage specification.

[[edg::r_ghost(void lemma(int n) { })]];
[[edg::r_ghost(int gv = 3)]];
int real = 1;
namespace N {
  [[edg::r_ghost(int nv = 4)]];
  [[edg::r_ghost(void nlem(int n) { })]];
}
extern "C" {
  [[edg::r_ghost(void clem(int n) { })]];
}
