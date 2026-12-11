//type:fn
//options_all:--c23 --clang_version=210108
//remark:[GH #?] The signature code D of a registered attribute in C: the argument is spec-only code
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:10
//match_regex:(line 14: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 17: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 20: error:\s+attribute\s+does\s+not\s+apply\s+to\s+any\s+entity|line 23: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 26: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 29: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 33: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 37: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 40: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 44: error:\s+expected\s+a\s+declaration)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// The same as GH-spec-only-signature in C23.

#if TEST_NUMBER == 1
// The kept tokens of the argument are not an argument: on a declaration.
[[edg::r_ghost(int g)]] int y1;
#elif TEST_NUMBER == 2
// On a class.
struct [[edg::r_ghost(int g)]] S2 { };
#elif TEST_NUMBER == 3
// On a class definition in front of the declaration.
[[edg::r_ghost(int g)]] struct S3 { };
#elif TEST_NUMBER == 4
// On a parameter.
void f4(int x, [[edg::r_ghost(int g)]] int p);
#elif TEST_NUMBER == 5
// On a function.
[[edg::r_ghost(void lem() { })]] void f5(void);
#elif TEST_NUMBER == 6
// After the parameter list of a function.
void f6(void) [[edg::r_ghost(int g)]];
#elif TEST_NUMBER == 7
// On a statement that is not a null statement.
void f7(int x) {
  [[edg::r_ghost(x = 1)]] x = 2;
}
#elif TEST_NUMBER == 8
// On a typedef.
[[edg::r_ghost(typedef int T)]] typedef int U8;
#elif TEST_NUMBER == 9
// The tokens stop at the right parenthesis that closes the argument list, whatever nests in them.
[[edg::r_ghost(f(a, (b)) [c] {d; (e)})]] int y9;
int ok9;
#elif TEST_NUMBER == 10
// No tokens.
[[edg::r_ghost()]] int y10;
#endif
