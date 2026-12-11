//type:fn
//options_all:--c++20
//remark:[GH #?] A spec-only variable cannot have a destructor
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:8
//match_regex:(line 24: error:\s+variable\s+"c1"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor|line 36: error:\s+variable\s+"e2"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor|line 48: error:\s+variable\s+"d3"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor|line 60: error:\s+variable\s+"a4"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor|line 71: error:\s+variable\s+"m5"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor|line 81: error:\s+variable\s+"N6::e6"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor|line 92: error:\s+variable\s+"v7"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor|line 104: error:\s+variable\s+"b8"\s+has\s+a\s+class\s+type\s+with\s+a\s+non-trivial\s+destructor:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+destructor)
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// A variable that spec-only code declares is not in the program that the back ends generate, but a class that has
// a destructor makes the front end destroy it where its scope ends, in code that is not spec-only (and, with it, a
// cleanup of the scope).  Every case has its own diagnostic at its own line.  A class with a constructor and a
// trivial destructor is accepted (GH-spec-only-class-type-ok).

#if TEST_NUMBER == 1
// A ghost local of a class type that has a destructor and a constructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
int f1() {
  [[edg::r_ghost(D0 c1 = D0(1))]];
  return 1;
}
#elif TEST_NUMBER == 2
// A ghost local of a class type that has a destructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
int f2() {
  [[edg::r_ghost(E0 e2)]];
  return 1;
}
#elif TEST_NUMBER == 3
// A ghost local that is initialized by a constructor of a class that has a destructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
int f3() {
  [[edg::r_ghost(D0 d3 = D0(4))]];
  return 1;
}
#elif TEST_NUMBER == 4
// A ghost local that is an array of a class type that has a destructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
int f4() {
  [[edg::r_ghost(E0 a4[2])]];
  return 1;
}
#elif TEST_NUMBER == 5
// A ghost variable of a class type with a member that has a destructor, at file scope.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
[[edg::r_ghost(M0 m5)]];
#elif TEST_NUMBER == 6
// A ghost variable of a class type that has a destructor, at namespace scope.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
namespace N6 {
  [[edg::r_ghost(E0 e6)]];
}
#elif TEST_NUMBER == 7
// A ghost local of a class type that has a virtual destructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
int f7() {
  [[edg::r_ghost(V0 v7)]];
  return 1;
}
#elif TEST_NUMBER == 8
// A ghost local of a class type with a base class that has a destructor.
struct C0 { C0() { } };
struct E0 { ~E0() { } };
struct D0 { D0(int) { } ~D0() { } };
struct M0 { E0 m; };
struct V0 { virtual ~V0() { } };
struct B0 : E0 { };
int f8() {
  [[edg::r_ghost(B0 b8)]];
  return 1;
}
#endif
