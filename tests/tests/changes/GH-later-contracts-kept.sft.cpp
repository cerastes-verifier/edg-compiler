//type:fp
//options:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] Attributes that must match of later declarations are kept
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//
// A later declaration's attribute that must match is not attached to the
// function when it is equivalent to the first one's.  Constants are compared
// by value and types without regard to how they were computed, so the written
// text of the later declaration is kept on a list of the routine,
// unattached_contract_attributes, in declaration order; the routine's own
// attributes are unchanged.  Below, the position of each attribute says where
// it was written.
// 12/28/26  [GH #?]

int g;

// A second declaration and the definition, each written otherwise than the
// first declaration.
void f(int n) [[edg::r_pre(n < (int)sizeof(int))]];
void f(int n) [[edg::r_pre(n < (int)sizeof(__typeof__(g + 0)))]];
void f(int n) [[edg::r_pre(n < (int)sizeof(float))]] { }

// A member's definition outside its class.
struct S {
  void m(int n) [[edg::r_pre(n < (int)sizeof(char[100]))]];
};
void S::m(int n) [[edg::r_pre(n < (int)sizeof(int[25]))]] { }

// Nothing is kept for a declaration without the attribute, nor for the first
// declaration that has it.
void h(int n);
void h(int n) [[edg::r_pre(n < 5)]];
void h(int n) { }

/* @filter
file-scope routine [unattached_contract_attributes]
  source_corresp/name, source_corresp/attributes,
  unattached_contract_attributes
file-scope attribute [syntactic_location==post func]
  next, name, position.seq
 */
