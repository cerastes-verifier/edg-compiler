//type:fn
//options_all:--c23
//remark:[GH #?] A registered attribute of a typedef's function type on a declarator that is not a typedef's in C
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:17
//match_regex:(line 16: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 19: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 23: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 28: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 31: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 34: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 38: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 43: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 48: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 51: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 54: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 57: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 60: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 64: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 69: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 76: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here|line 81: error: attribute\s+"edg::r_tpre"\s+does\s+not\s+apply\s+here)
// 12/22/26  [GH #?]
//
// An attribute with the flag RAF_TYPEDEF_FUNCTION_TYPE does not appertain to
// the function type of a declarator that is not the one of a typedef
// declaration.  The regular expression has an alternative for each case,
// anchored to the line of its error.

#if TEST_NUMBER == 1
// A variable of pointer to function.
int (*v1)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 2
// An extern variable.
extern int (*v2)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 3
// A static variable in a function body.
int f3(void) {
  static int (*v3)(int x) [[edg::r_tpre(x > 0)]] = 0;
  return v3 == 0;
}
#elif TEST_NUMBER == 4
// A parameter of pointer to function type.
void f4(int (*cb)(int x) [[edg::r_tpre(x > 0)]]);
#elif TEST_NUMBER == 5
// A parameter of function type.
void f5(int cb(int x) [[edg::r_tpre(x > 0)]]);
#elif TEST_NUMBER == 6
// An unnamed parameter.
void f6(int (*)(int x) [[edg::r_tpre(x > 0)]]);
#elif TEST_NUMBER == 7
// A member of a structure.
struct S7 {
  int (*cb)(int x) [[edg::r_tpre(x > 0)]];
};
#elif TEST_NUMBER == 8
// A member of a union.
union U8 {
  int (*cb)(int x) [[edg::r_tpre(x > 0)]];
  int i;
};
#elif TEST_NUMBER == 9
// An array of pointers to functions.
int (*a9[2])(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 10
// A pointer to a pointer to a function.
int (**p10)(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 11
// A function that returns a pointer to function: its own parameter list.
int (*h11(int y) [[edg::r_tpre(y > 0)]])(int x);
#elif TEST_NUMBER == 12
// A function that returns a pointer to function: the returned type.
int (*h12(int y))(int x) [[edg::r_tpre(x > 0)]];
#elif TEST_NUMBER == 13
// A definition of such a function.
int (*h13(int y))(int x) [[edg::r_tpre(x > 0)]] { return 0; }
#elif TEST_NUMBER == 14
// A type-id in a cast.
void *f14(void) {
  return (void *)(int (*)(int x) [[edg::r_tpre(x > 0)]])0;
}
#elif TEST_NUMBER == 15
// A compound literal.
int f15(void) {
  return ((int (*)(int x) [[edg::r_tpre(x > 0)]]){0}) == 0;
}
#elif TEST_NUMBER == 16
// A generic association.
typedef int F16(int);
int f16(void) {
  return _Generic((F16 *)0,
                  int (*)(int x) [[edg::r_tpre(x > 0)]]: 1, default: 0);
}
#elif TEST_NUMBER == 17
// A function declaration in a function body.
void f17(void) {
  extern int lf(int x) [[edg::r_tpre(x > 0)]];
}
#endif
