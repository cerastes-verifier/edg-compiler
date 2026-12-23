//type:fp
//options:--c23:--c17:--c17 --trigraphs
//options_all:-E --separate_pp_tokens
//remark:[GH #?] Preprocessing output with white space between all the tokens of an expansion (--separate_pp_tokens)
//cases:3
//match_regex:^x1 \? \? =$
//match_regex:^x2 \? \? <:$
//match_regex:\A(?![\s\S]*^x1 \?\?=)
// 12/23/26  [GH #?]
//
// Two "?" that are brought together by a "##" (which gives no token) could start a trigraph when the output
// is read again: white space separates them.

#define P(a, b) a##b
x1 P(?, ?)=
x2 P(?, ?) P(<, :)
