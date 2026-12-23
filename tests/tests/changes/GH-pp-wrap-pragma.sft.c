//type:fn
//options:--c23 --diag_error=pp_value_wraps
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//match_regex:line 10: error: integer\s+wraparound
//match_regex:line 16: error: integer\s+wraparound
//match_regex:^2 errors detected
// 12/23/26  [GH #?]
//
// Diagnostic pragmas apply to pp_value_wraps.
#if 0u - 1
#endif
#pragma diag_suppress pp_value_wraps
#if 0u - 2
#endif
#pragma diag_default pp_value_wraps
#if 0u - 3
#endif
int i;
