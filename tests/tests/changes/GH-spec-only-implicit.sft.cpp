//type:fn
//options_all:--g++ --c++20
//remark:[GH #?] A spec-only routine that real code names through an attribute or an overload resolution that no expression node names
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:line 20: error:\s+(function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 27: error:\s+(function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 35: error:\s+(function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code|line 41: error:\s+(function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The name of a spec-only function can only be used in spec-only code: the routine of the cleanup attribute of a
// variable (no expression names it) and the operator new and operator delete that overload resolution selects for a
// new-expression (the expression node of the new-expression has the routine, and the function that builds the
// operand of a name is not called) are names too.  The error is in the front end proper (not in the lowering of the
// IL, which a program that embeds the front end without it never runs).  Every case has its own error at its own line.

#if TEST_NUMBER == 1
// The cleanup attribute.
[[edg::r_ghost(void lem1(int* n) { })]];
void f1() {
  int x __attribute__((cleanup(lem1))) = 0; //!re (function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 2
// A placement new that overload resolution gives to a spec-only operator new.
void* operator new(unsigned long n, long tag) { static int buf[4]; return buf; }
[[edg::r_ghost(void* operator new(unsigned long n, int tag) { return 0; })]];
int* f2() {
  return new (1) int; //!re (function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 3
// The operator delete that is called when the constructor throws.
void* operator new(unsigned long n, int tag) { static int buf[4]; return buf; }
[[edg::r_ghost(void operator delete(void* p, int tag) noexcept { })]];
struct C3 { C3() { } };
C3* f3() {
  return new (1) C3; //!re (function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#elif TEST_NUMBER == 4
// An operator new[].
[[edg::r_ghost(void* operator new[](unsigned long n, int tag) { return 0; })]];
int* f4() {
  return new (1) int[3]; //!re (function|variable)\s+"[^"]*"\s+is\s+spec\-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec\-only\s+code
}
#endif
