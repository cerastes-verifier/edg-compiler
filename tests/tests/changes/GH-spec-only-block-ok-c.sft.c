//type:fp
//options_all:--c23 --no_il_lowering --il_display --clang_version=210108
//remark:[GH #?] Spec-only code in a block in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:^  name:\s+func-scope id-name@X+: "g"\n(    .+\n|  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+func-scope id-name@X+: "h"\n(    .+\n|  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "g"\n  decl_position\.seq:\s+25\n  decl_position\.column:\s+22\n
//match_regex:^  name:\s+(file|func)-scope id-name@X+: "h"\n  decl_position\.seq:\s+29\n  decl_position\.column:\s+24\n
//match_regex:^position\.seq:\s+25\nposition\.column:\s+18\nend_position\.seq:\s+25\nend_position\.column:\s+27\nnext:.*\nparent:.*\nattributes:\s+NULL\n(has_associated_pragma:.*\n)?kind:\s+stmk_decl
//match_regex:^position\.seq:\s+29\nposition\.column:\s+20\nend_position\.seq:\s+29\nend_position\.column:\s+29\nnext:.*\nparent:.*\nattributes:\s+NULL\n(has_associated_pragma:.*\n)?kind:\s+stmk_decl
//match_regex:^position\.seq:\s+26\nposition\.column:\s+18\nend_position\.seq:\s+26\nend_position\.column:\s+27\nnext:.*\nparent:.*\nattributes:\s+file-scope attribute@X+\n(has_associated_pragma:.*\n)?kind:\s+stmk_expr
//match_regex:^position\.seq:\s+27\nposition\.column:\s+18\nend_position\.seq:\s+27\nend_position\.column:\s+26\nnext:.*\nparent:.*\nattributes:\s+file-scope attribute@X+\n(has_associated_pragma:.*\n)?kind:\s+stmk_expr
//match_regex:^position\.seq:\s+33\nposition\.column:\s+22\nend_position\.seq:\s+33\nend_position\.column:\s+27\nnext:.*\nparent:.*\nattributes:\s+file-scope attribute@X+\n(has_associated_pragma:.*\n)?kind:\s+stmk_expr
//match_regex:^  name:\s+file-scope id-name@X+: "lemma"\n(  .+\n)*?  attributes:\s+file-scope attribute@X+\nnext:
// 12/10/26  [GH #?]
//
// A null statement with an attribute whose signature is "(D)", directly in a block, is replaced by the code of
// the attribute: a variable declared by it is the ordinary local variable, with a copy of the attribute on it
// (its declaration statement has none), and an expression is the ordinary expression statement, with the
// copy on it, at the positions of its own tokens.  The same inside a nested block and after a case label.

[[edg::r_ghost(void lemma(int n) { })]];
void f(int x) {
  [[edg::r_ghost(int g = x)]];
  [[edg::r_ghost(g = g + 1)]];
  [[edg::r_ghost(lemma(g))]];
  {
    [[edg::r_ghost(int h = 2)]];
  }
  switch (x) {
    case 1:
      [[edg::r_ghost(g = 7)]];
      break;
    default: ;
  }
  x = x + 1;
}
