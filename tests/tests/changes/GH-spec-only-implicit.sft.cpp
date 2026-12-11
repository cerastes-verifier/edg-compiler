//type:fn
//options_all:--g++ --c++20
//remark:[GH #?] A spec-only routine that real code names through an attribute or an overload resolution that no expression node names (and the spec-only operators new and delete, which are refused at their declaration)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:line 23: error:\s+(function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 28: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 35: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one|line 42: error:\s+(function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The name of a spec-only function can only be used in spec-only code: the routine of the cleanup attribute of a
// variable (no expression names it) and the operator new and operator delete that overload resolution selects for a
// new-expression (the expression node of the new-expression has the routine, and the function that builds the
// operand of a name is not called) are names too.  The error is in the front end proper (not in the lowering of the
// IL, which a program that embeds the front end without it never runs).  A spec-only operator function is refused
// where it is declared, the operators new and delete too (cases 2 to 4: the routine that a new-expression would
// select is the real one then, and the new-expression has no error of its own).  Every case has its own error at its
// own line.

#if TEST_NUMBER == 1
// The cleanup attribute.
[[edg::r_ghost(void lem1(int* n) { })]];
void f1() {
  int x __attribute__((cleanup(lem1))) = 0; //!re (function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 2
// A placement new that overload resolution gives to a spec-only operator new.
void* operator new(unsigned long n, long tag) { static int buf[4]; return buf; }
[[edg::r_ghost(void* operator new(unsigned long n, int tag) { return 0; })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
int* f2() {
  return new (1) int;
}
#elif TEST_NUMBER == 3
// The operator delete that is called when the constructor throws.
void* operator new(unsigned long n, int tag) { static int buf[4]; return buf; }
[[edg::r_ghost(void operator delete(void* p, int tag) noexcept { })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
struct C3 { C3() { } };
C3* f3() {
  return new (1) C3;
}
#elif TEST_NUMBER == 4
// An operator new[].
[[edg::r_ghost(void* operator new[](unsigned long n, int tag) { return 0; })]]; //!re (function|variable)\s+"[^\n]*"\s+is\s+an\s+operator\s+function:\s+spec\-only\s+code\s+cannot\s+declare\s+one
int* f4() {
  return new (1) int[3];
}
#endif
