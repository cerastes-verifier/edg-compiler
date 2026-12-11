//type:fp
//options_all:--g++ --c++20
//remark:[GH #?] What stays accepted of the routines that attributes and new-expressions name
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?![\s\S]*error)
// 12/11/26  [GH #?]
//
// The cleanup attribute with a routine of the program, in the code of the program and in spec-only code (where a
// lemma can be named); new-expressions of the program with the operators of the program; spec-only operators in
// spec-only code.

#if TEST_NUMBER == 1
void real_cleanup(int *p) { }
[[edg::r_ghost(void lem1(int* n) { })]];
void f1() {
  int x __attribute__((cleanup(real_cleanup))) = 0;
  [[edg::r_ghost(int g __attribute__((cleanup(lem1))) = 0)]];
  [[edg::r_ghost(int h __attribute__((cleanup(real_cleanup))) = 0)]];
}
#elif TEST_NUMBER == 2
void* operator new(unsigned long n, long tag) { static int buf[4]; return buf; }
void operator delete(void* p, long tag) noexcept { }
[[edg::r_ghost(void* operator new(unsigned long n, int tag) { return 0; })]];
[[edg::r_ghost(void operator delete(void* p, int tag) noexcept { })]];
struct C { C() { } };
int* f2() {
  [[edg::r_ghost(C* p = new (1) C)]];
  return new (1L) int;
}
C* f3() { return new (2L) C; }
#endif
