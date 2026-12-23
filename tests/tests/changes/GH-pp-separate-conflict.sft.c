//type:fc
//options:--no_token_separators_in_pp_output:--old_c:--old_style_preprocessing:--microsoft
//options_all:-E --separate_pp_tokens
//remark:[GH #?] Preprocessing output with white space between all the tokens of an expansion (--separate_pp_tokens)
//cases:4
//match_regex:the\s+option\s+--separate_pp_tokens\s+cannot\s+be\s+used\s+with
// 12/23/26  [GH #?]
//
// Where the front end makes tokens from the text of an expansion, or no separator is wanted, the option
// cannot be used.

int i;
