//type:fn
//options_all:--c23
//remark:[GH #?] A spec-only variable in a block has automatic storage duration (C23)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:4
//match_regex:(line 16: error:\s+variable\s+"s1"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 22: error:\s+variable\s+"s2"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 28: error:\s+variable\s+"s3"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration|line 34: error:\s+variable\s+"s4"\s+is\s+static,\s+thread-local\s+or\s+extern:\s+a\s+spec-only\s+variable\s+in\s+a\s+block\s+must\s+have\s+automatic\s+storage\s+duration)
//match_regex:^1 error detected in the compilation
// 12/11/26  [GH #?]
//
// The C23 side of GH-spec-only-storage: static (the initializer of a static variable is a constant), thread_local and
// extern ghost locals are errors, each at its own line.

#if TEST_NUMBER == 1
// A static ghost local.
int f1(void) {
  [[edg::r_ghost(static int s1 = 3)]];
  return 1;
}
#elif TEST_NUMBER == 2
// A static ghost local without an initializer.
int f2(void) {
  [[edg::r_ghost(static int s2)]];
  return 1;
}
#elif TEST_NUMBER == 3
// A thread-local static ghost local.
int f3(void) {
  [[edg::r_ghost(static thread_local int s3 = 4)]];
  return 1;
}
#elif TEST_NUMBER == 4
// An extern ghost local.
int f4(void) {
  [[edg::r_ghost(extern int s4)]];
  return 1;
}
#endif
