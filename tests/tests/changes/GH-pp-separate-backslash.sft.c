//type:fn
//options_all:--c23 -E --separate_pp_tokens
//remark:[GH #?] Preprocessing output with white space between all the tokens of an expansion (--separate_pp_tokens)
//match_regex:line\s+14:\s+error:\s+a\s+"\\"\s+token\s+ends\s+a\s+line
//match_regex:line\s+16:\s+error:\s+a\s+"\\"\s+token\s+ends\s+a\s+line
//match_regex:^2\s+errors\s+detected
// 12/23/26  [GH #?]
//
// A backslash that ends a line of the output is a line splice when the output is read again, and no white
// space can prevent that: it is an error (the "\" token makes the program invalid anyway).

#define B(x) x

B(\)
a
b \\

c
