//type:fn
//options:--c23 --clang_version=210108:--c23 --clang_version=210108 --separate_pp_tokens
//remark:[GH #?] Preprocessing output with white space between all the tokens of an expansion (--separate_pp_tokens)
//cases:2
//match_regex:line\s+21:\s+warning:\s+concatenation\s+with\s+"/"\s+in\s+macro\s+"P"
//match_regex:line\s+21:\s+error:\s+expected\s+an\s+expression
//match_regex:line\s+22:\s+error:\s+operand\s+of\s+"\*"\s+must\s+be\s+a\s+pointer
//match_regex:line\s+23:\s+error:\s+identifier\s+"xy"\s+is\s+undefined
//match_regex:line\s+24:\s+warning:\s+concatenation\s+with\s+"/"\s+in\s+macro\s+"P"
//match_regex:line\s+25:\s+error:\s+this\s+operator\s+is\s+not\s+allowed
//match_regex:^4\s+errors\s+detected
// 12/23/26  [GH #?]
//
// A "##" that gives no token is diagnosed as before, and the front end reads the same tokens.

#define P(a, b) a##b
#define Q(a, b, c) a##b##c
#define S(x) #x
#define XS(x) S(x)

int u = 8 P(/, /) 2;
int v = 8 Q(/, , *) 2;
int w = P(x, y);
_Static_assert(sizeof(XS(P(/, /))) == 3, "");
int P(y, 1) = 1 P(+, =)
2;
