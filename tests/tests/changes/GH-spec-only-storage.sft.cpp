//type:fn
//options_all:--c++20
//remark:[GH #?] A spec-only variable in a block has automatic storage duration
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:7
//match_regex:(line 20: error:\s+variable\s+"s1"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 28: error:\s+variable\s+"s2"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 36: error:\s+variable\s+"s3"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 44: error:\s+variable\s+"s4"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 52: error:\s+variable\s+"s5"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 61: error:\s+variable\s+"s6"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 70: error:\s+variable\s+"s7"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration)
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// A variable that spec-only code declares in a block must have automatic storage duration.  A static one with a
// dynamic initializer made the front end that generates C read freed memory at the end of the file (the code is
// not lowered); the other storage durations are refused with it, whatever the initializer is.  Every case has its
// own diagnostic at its own line.

#if TEST_NUMBER == 1
// A static ghost local with a constant initializer.
struct S { S(); S(int); };
int ext(int);
int f1() {
  [[edg::r_ghost(static int s1 = 3)]];
  return 1;
}
#elif TEST_NUMBER == 2
// A static ghost local with a dynamic initializer.
struct S { S(); S(int); };
int ext(int);
int f2(int x) {
  [[edg::r_ghost(static int s2 = ext(x))]];
  return 1;
}
#elif TEST_NUMBER == 3
// A thread-local ghost local.
struct S { S(); S(int); };
int ext(int);
int f3(int x) {
  [[edg::r_ghost(thread_local int s3 = ext(x))]];
  return 1;
}
#elif TEST_NUMBER == 4
// An extern ghost local.
struct S { S(); S(int); };
int ext(int);
int f4() {
  [[edg::r_ghost(extern int s4)]];
  return 1;
}
#elif TEST_NUMBER == 5
// A static ghost local of a class type with a constructor.
struct S { S(); S(int); };
int ext(int);
int f5(int x) {
  [[edg::r_ghost(static S s5 = S(x))]];
  return 1;
}
#elif TEST_NUMBER == 6
// A static ghost local without an initializer, in a nested block of a loop.
struct S { S(); S(int); };
int ext(int);
int f6(int x) {
  for (int i = 0; i < x; ++i) {
    [[edg::r_ghost(static int s6)]];
  }
  return 1;
}
#elif TEST_NUMBER == 7
// A static constexpr ghost local.
struct S { S(); S(int); };
int ext(int);
int f7() {
  [[edg::r_ghost(static constexpr int s7 = 5)]];
  return 1;
}
#endif
