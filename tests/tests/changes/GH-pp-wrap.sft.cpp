//type:fn
//options:--c++20 --diag_error=pp_value_wraps:--c++20 --clang_version=210108 --diag_error=pp_value_wraps:--c++23 --gnu_version=150000 --diag_error=pp_value_wraps:--c++20 --clang_version=210108 --diag_error=pp_value_wraps -E
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:4
//match_regex:line 23: error: integer\s+wraparound
//match_regex:line 25: error: integer\s+wraparound
//match_regex:line 27: error: integer\s+wraparound
//match_regex:line 29: error: integer\s+wraparound
//match_regex:line 31: error: integer\s+wraparound
//match_regex:line 33: error: integer\s+wraparound
//match_regex:line 35: error: integer\s+wraparound
//match_regex:line 37: error: integer\s+wraparound
//match_regex:line 39: error: integer\s+wraparound
//match_regex:line 41: error: integer\s+wraparound
//match_regex:line 43: error: integer\s+wraparound
//match_regex:^11 errors detected
// 12/23/26  [GH #?]
//
// The diagnostic pp_value_wraps (see GH-pp-wrap-c.sft.c) in C++.  Signed
// overflow of "+", "-", "*", "/" is an error of its own there (#61), and is
// reported once; "true", "false" and the results of comparisons are computed
// in int.
#if 0u - 1 > 0
#endif
#if false - 1u > 0
#endif
#if -1 > 0u
#endif
#if ~0 == 18446744073709551615u
#endif
#if (true << 31) < 0
#endif
#if ((1 < 2) << 31) < 0
#endif
#if (!0 << 31) < 0
#endif
#if (1 << 63) < 0
#endif
#if (-9223372036854775807 - 1) % -1 == 0
#endif
#if U'\x10000' * U'\x10000' == 0
#endif
#if -U'\x1' > 0
#endif
int i;
