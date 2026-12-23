//type:fn
//options:--c23 --diag_error=pp_value_wraps:--c23 --clang_version=210108 --diag_error=pp_value_wraps
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:2
//match_regex:line 13: error: integer\s+wraparound
//match_regex:line 15: error: integer\s+wraparound
//match_regex:line 18: error: integer\s+wraparound
//match_regex:^3 errors detected
// 12/23/26  [GH #?]
//
// The parameters of #embed and __has_embed are preprocessing expressions too.
// The one of __has_embed is evaluated wherever __has_embed is written.
#if __has_embed(__FILE__ limit(0u - 1))
#endif
#if 0 && __has_embed(__FILE__ limit(0u - 1))
#endif
const unsigned char a[] = {
#embed __FILE__ limit(0u - 1)
};
