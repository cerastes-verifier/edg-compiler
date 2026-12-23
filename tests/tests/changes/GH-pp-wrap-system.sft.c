//type:fn
//options:--c23 --gnu_version=150000 --diag_error=pp_value_wraps:--c23 --clang_version=210108 --diag_error=pp_value_wraps
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:2
//match_regex:line 15: error: integer\s+wraparound
//match_regex:line 17: error: integer\s+wraparound
//match_regex:^2 errors detected
// 12/23/26  [GH #?]
//
// Raised to an error, pp_value_wraps is reported in a system header too, where
// a discretionary error would be dropped.  (The file includes itself and makes
// itself a system header there.)
#if __INCLUDE_LEVEL__ == 1
#pragma GCC system_header
#if 0u - 1
#endif
#if -1 > 0u
#endif
#else
#include __FILE__
int i;
#endif
