//type:fn
//options_all:--c23 --clang_version=210108
//remark:[GH #?] An attribute-declaration with spec-only code carries nothing else, in C23
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:14
// 12/23/26  [GH #?]
//
// The C23 counterpart of GH-spec-only-alone: each case is one error, at its own line.

//match_regex:(line 14: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 17: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 20: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 23: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 26: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 29: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 32: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 35: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 38: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 42: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 47: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 52: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 57: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 64: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone)
//match_regex:^1 error detected in the compilation
#if TEST_NUMBER == 1
// A standard attribute before, at file scope.
[[maybe_unused]] [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 2
// A standard attribute after.
[[edg::r_ghost(int g = 1)]] [[maybe_unused]];
#elif TEST_NUMBER == 3
// Another attribute in the same list.
[[edg::r_ghost(int g = 1), gnu::unused]];
#elif TEST_NUMBER == 4
// An attribute that is not recognized.
[[nosuch::a]] [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 5
// A GNU attribute before.
__attribute__((constructor)) [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 6
// A GNU attribute after.
[[edg::r_ghost(int g = 1)]] __attribute__((constructor));
#elif TEST_NUMBER == 7
// An alignment specifier.
alignas(16) [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 8
// The C spelling of an alignment specifier, after.
[[edg::r_ghost(int g = 1)]] _Alignas(16);
#elif TEST_NUMBER == 9
// The GNU keyword __extension__.
__extension__ [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 10
// A standard attribute on a ghost statement.
void f(int n) {
  [[maybe_unused]] [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 11
// A GNU attribute on a ghost statement.
void f(int n) {
  __attribute__((unused)) [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 12
// An alignment specifier on a ghost statement.
void f(int n) {
  alignas(16) [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 13
// __extension__ on a ghost statement.
void f(int n) {
  __extension__ [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 14
// After a case label.
void f(int n) {
  switch (n) {
  case 1:
    __attribute__((unused)) [[edg::r_ghost(int g = 1)]];
    break;
  }
}
#endif
