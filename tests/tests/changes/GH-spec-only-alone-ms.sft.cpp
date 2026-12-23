//type:fn
//options_all:--c++20 --microsoft
//remark:[GH #?] An attribute-declaration with spec-only code carries no Microsoft attribute
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
// 12/23/26  [GH #?]
//
// The Microsoft attributes are written with the attribute-declaration too: each case is one error, at its line.
//match_regex:(line 12: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 14: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone|line 17: error:\s+attribute\s+"edg::r_ghost"\s+has\s+spec-only\s+code\s+and\s+stands\s+alone)
//match_regex:^1 error detected in the compilation
#if TEST_NUMBER == 1
__declspec(noinline) [[edg::r_ghost(int g = 1)]];
#elif TEST_NUMBER == 2
[[edg::r_ghost(int g = 1)]] __declspec(noinline);
#elif TEST_NUMBER == 3
void f(int n) {
  __declspec(noinline) [[edg::r_ghost(int g = 1)]];
}
#endif
