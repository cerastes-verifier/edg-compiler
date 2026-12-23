//type:fp
//options:--c23:--c23 --clang_version=210108:--c23 --diag_error=pp_value_wraps --diag_suppress=pp_value_wraps:--c23 --diag_suppress=pp_value_wraps
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:4
//match_regex:\A(?![\s\S]*(wraparound|error))
// 12/23/26  [GH #?]
//
// The diagnostic pp_value_wraps is a remark: without an option that asks for
// it, a preprocessing expression that wraps is read as before.
#if 0u - 1 < 1
#error
#endif
#if -1 < 0u
#error
#endif
#if (2u << 63) != 0
#error
#endif
int i;
