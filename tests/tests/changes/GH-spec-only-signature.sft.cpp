//type:fn
//options_all:--c++20
//remark:[GH #?] The signature code D of a registered attribute: the argument is spec-only code, kept as tokens
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:10
//match_regex:(line 17: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 20: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 23: error:\s+attribute\s+does\s+not\s+apply\s+to\s+any\s+entity|line 26: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 29: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 32: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 36: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 40: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 43: error:\s+attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here|line 47: error:\s+expected\s+a\s+declaration)
//match_regex:^1 error detected in the compilation
// 12/10/26  [GH #?]
//
// A registered attribute whose signature is "(D)" (the test attribute edg::r_ghost) keeps the tokens of its
// argument.  Nothing scans them yet where the attribute is on a declaration, a class, a parameter, a function
// or a statement that is not a null statement: the attribute does not apply there.  Every case has its own
// diagnostic at its own line.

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
