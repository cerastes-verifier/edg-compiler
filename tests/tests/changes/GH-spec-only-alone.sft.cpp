//type:fn
//options_all:--c++20 --instantiate=used --clang_version=210108
//remark:[GH #?] An attribute-declaration with spec-only code carries nothing else
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:28
// 12/23/26  [GH #?]
//
// An attribute-declaration, or a null statement, with spec-only code stands alone: another compiler reads it
// without the code, so what is written with the attribute applies to something else.  Each case is one error,
// at its own line.

//match_regex:(line 16: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 19: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 22: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 25: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 28: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 31: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 34: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 37: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 40: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 43: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 46: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 49: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 52: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 55: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 59: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 64: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 69: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 74: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 79: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 84: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 89: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 94: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 99: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 107: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 115: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 121: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 126: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 133: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone)
//match_regex:^1 error detected in the compilation
#if TEST_NUMBER == 1
// A standard attribute before, at file scope.
[[maybe_unused]] [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 2
// A standard attribute after.
[[edg::r_ghost(int g = 1)]] [[maybe_unused]];
#elif TEST_NUMBER == 3
// Another attribute after, in the same list.
[[edg::r_ghost(int g = 1), maybe_unused]];
#elif TEST_NUMBER == 4
// Another attribute before, in the same list.
[[maybe_unused, edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 5
// An attribute that is not recognized (it may not be recorded).
[[nosuch::a]] [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 6
// A registered attribute without code.
[[edg::r_fn]] [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 7
// A GNU attribute before.
__attribute__((constructor)) [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 8
// A GNU attribute after.
[[edg::r_ghost(int g = 1)]] __attribute__((constructor));
#elif TEST_NUMBER == 9
// A GNU attribute that is not recognized.
__attribute__((nosuch_attr)) [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 10
// An alignment specifier before.
alignas(16) [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 11
// An alignment specifier after.
[[edg::r_ghost(int g = 1)]] alignas(16);
#elif TEST_NUMBER == 12
// The GNU keyword __extension__.
__extension__ [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 13
// A linkage specification without braces.
extern "C" [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 14
// A linkage specification without braces, C++.
extern "C++" [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 15
// In a namespace.
namespace N {
  [[gnu::unused]] [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 16
// In a braced linkage specification.
extern "C" {
  __attribute__((constructor)) [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 17
// A standard attribute before a ghost statement.
void f(int n) {
  [[maybe_unused]] [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 18
// Another attribute in the same list of a ghost statement.
void f(int n) {
  [[edg::r_ghost(int g = 1), likely]];
}
#elif TEST_NUMBER == 19
// A GNU attribute before a ghost statement.
void f(int n) {
  __attribute__((unused)) [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 20
// A GNU attribute after it.
void f(int n) {
  [[edg::r_ghost(int g = 1)]] __attribute__((unused));
}
#elif TEST_NUMBER == 21
// An alignment specifier on it.
void f(int n) {
  alignas(16) [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 22
// An attribute that is not recognized on a ghost statement.
void f(int n) {
  [[nosuch::a]] [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 23
// A registered attribute of a statement on it.
void f(int n) {
  [[edg::r_stmt(n > 0)]] [[edg::r_ghost(int g = 1)]];
  n++;
}
#elif TEST_NUMBER == 24
// A fallthrough attribute on it.
void f(int n) {
  switch (n) {
  case 1:
    [[fallthrough]] [[edg::r_ghost(int g = 1)]];
  case 2:
    break;
  }
}
#elif TEST_NUMBER == 25
// A standard attribute after the colon of a label.
void f(int n) {
 L: [[maybe_unused]] [[edg::r_ghost(int g = 1)]];
  if (n) goto L;
}
#elif TEST_NUMBER == 26
// __extension__ on a ghost statement.
void f(int n) {
  __extension__ [[edg::r_ghost(int g = 1)]];
}
#elif TEST_NUMBER == 27
// __extension__ after a label.
void f(int n) {
 L: __extension__ [[edg::r_ghost(int g = 1)]];
  if (n) goto L;
}
#elif TEST_NUMBER == 28
// A GNU attribute between the colon of a label and the statement: without the statement, another compiler can
// apply it to the declaration that follows.
void f(int n) {
 L: __attribute__((unused)) [[edg::r_ghost(int g = 1)]];
  if (n) goto L;
}
#endif
