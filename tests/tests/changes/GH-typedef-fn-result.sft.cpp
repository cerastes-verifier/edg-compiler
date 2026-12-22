//type:fp
//options_all:--c++20 --instantiate=used --no_il_lowering --il_display
//remark:[GH #?] A registered attribute of a typedef's function type can name the result
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:type:\s+file-scope type@X+: unsigned short\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+0
//match_regex:type:\s+file-scope type@X+: signed char\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+1
//match_regex:type:\s+file-scope type@X+: unsigned int\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+1
//match_regex:type:\s+file-scope type@X+: char \*\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+0
//match_regex:type:\s+file-scope type@X+: char \*\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+1
//match_regex:type:\s+file-scope type@X+: int &\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+0
//match_regex:type:\s+file-scope type@X+: int &\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+1
//match_regex:type:\s+file-scope type@X+: short\n(?:[^\n]*\n){0,3}kind:\s+enk_param_ref\nparam_ref.param_num:\s+1\nparam_ref.levels_up:\s+1
// 12/21/26  [GH #?]
//
// An attribute with the flag RAF_TYPEDEF_FUNCTION_TYPE whose signature starts
// with "R" names the result of the function type of a typedef as it names the
// result of a function: the result is a parameter reference with number 1 and
// 0 levels up, of the return type, and the parameters are 1 level up (with or
// without a result name).  See the recording.

// The result (unsigned short) and a parameter (signed char).
typedef unsigned short P0(signed char c) [[edg::r_tpost(r, r > c)]];
// Without a name, the parameters are one level up all the same.
typedef void P1(unsigned u) [[edg::r_tpost(u != 0u)]];
// A pointer result and a reference result.
typedef char *P2(char *s) [[edg::r_tpost(r, r == s)]];
typedef int &P3(int &a) [[edg::r_tpost(q, q == a)]];
struct S { short v; };
typedef S P4(short y) [[edg::r_tpost(r, r.v == y)]];
// The conditions of a precondition and of a postcondition together.
typedef bool P5(int x) [[edg::r_tpre(x > 0)]] [[edg::r_tpost(r, r || x < 9)]];
P0 *p0; P1 *p1; P2 *p2; P3 *p3; P4 *p4; P5 *p5;
