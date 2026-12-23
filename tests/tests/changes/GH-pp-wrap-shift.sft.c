//type:fn
//options:--c23 --clang_version=210108 --diag_error=pp_value_wraps:--c23 --gnu_version=150000 --diag_error=pp_value_wraps:--c++20 --clang_version=210108 --diag_error=pp_value_wraps
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:3
//match_regex:line 15: error: integer\s+wraparound
//match_regex:line 17: error: integer\s+wraparound
//match_regex:line 19: error: integer\s+wraparound
//match_regex:line 21: error: integer\s+wraparound
//match_regex:^4 errors detected
// 12/23/26  [GH #?]
//
// A shift count that is not less than the width is a warning in the GNU and
// Clang modes, and the shift is folded: pp_value_wraps reports it.  (In the
// standard modes it is an error, and so is a negative count in every mode.)
#if (1u << 64) == 0
#endif
#if (1 << 100) == 0
#endif
#if (1u >> 64) == 0
#endif
#if (-1 >> 64) == 0
#endif
int i;
