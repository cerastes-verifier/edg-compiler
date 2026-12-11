//type:fp
//options_all:--c23 --no_il_lowering --il_display
//remark:[GH #?] Spec-only code at file scope in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:^  name:\s+file-scope id-name@X+: "lemma"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+file-scope id-name@X+: "gv"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "real"\n(  .+\n)*?  attributes:\s+NULL\nnext:
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "lemma"\n  decl_position\.seq:\s+18\n  decl_position\.column:\s+21\n
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "gv"\n  decl_position\.seq:\s+19\n  decl_position\.column:\s+20\n
//match_regex:^kind:\s+registered\nnext:\s+NULL\nfamily:\s+std\nsyntactic_location:\s+prefix\nname:\s+file-scope other-text@X+: "r_ghost"\nnamespace_name:\s+file-scope other-text@X+: "edg"
// 12/10/26  [GH #?]
//
// What the argument of a spec-only attribute declares at file scope is the ordinary function or variable it is
// (a lemma, a ghost variable), at the position of its own name, with a copy of the attribute on it; an
// ordinary variable has none.

[[edg::r_ghost(void lemma(int n) { })]];
[[edg::r_ghost(int gv = 3)]];
int real = 1;
