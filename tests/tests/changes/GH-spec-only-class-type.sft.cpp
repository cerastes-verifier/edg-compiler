//type:fn
//options_all:--c++20
//remark:[GH #?] A spec-only variable cannot have a constructor or a destructor
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:6
//match_regex:(line 20: error:\s+variable\s+"c1"\s+has\s+a\s+class\s+type\s+that\s+is\s+not\s+trivial:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+constructor\s+or\s+a\s+destructor|line 29: error:\s+variable\s+"e2"\s+has\s+a\s+class\s+type\s+that\s+is\s+not\s+trivial:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+constructor\s+or\s+a\s+destructor|line 38: error:\s+variable\s+"d3"\s+has\s+a\s+class\s+type\s+that\s+is\s+not\s+trivial:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+constructor\s+or\s+a\s+destructor|line 47: error:\s+variable\s+"a4"\s+has\s+a\s+class\s+type\s+that\s+is\s+not\s+trivial:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+constructor\s+or\s+a\s+destructor|line 55: error:\s+variable\s+"c5"\s+has\s+a\s+class\s+type\s+that\s+is\s+not\s+trivial:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+constructor\s+or\s+a\s+destructor|line 62: error:\s+variable\s+"N6::e6"\s+has\s+a\s+class\s+type\s+that\s+is\s+not\s+trivial:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+constructor\s+or\s+a\s+destructor)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// A variable that spec-only code declares is not in the program that the back ends generate, but a class that has
// a constructor or a destructor makes the front end construct it where it is declared and destroy it where its
// scope ends, in code that is not spec-only.  Every case has its own diagnostic at its own line.

#if TEST_NUMBER == 1
// A ghost local of a class type that has a constructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
int f1() {
  [[edg::r_ghost(C0 c1)]];
  return 1;
}
#elif TEST_NUMBER == 2
// A ghost local of a class type that has a destructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
int f2() {
  [[edg::r_ghost(E0 e2)]];
  return 1;
}
#elif TEST_NUMBER == 3
// A ghost local that is initialized by a constructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
int f3() {
  [[edg::r_ghost(D0 d3 = D0(4))]];
  return 1;
}
#elif TEST_NUMBER == 4
// A ghost local that is an array of a class type that has a destructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
int f4() {
  [[edg::r_ghost(E0 a4[2])]];
  return 1;
}
#elif TEST_NUMBER == 5
// A ghost variable of a class type that has a constructor, at file scope.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
[[edg::r_ghost(C0 c5)]];
#elif TEST_NUMBER == 6
// A ghost variable of a class type that has a destructor, at namespace scope.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
namespace N6 {
  [[edg::r_ghost(E0 e6)]];
}
#endif
