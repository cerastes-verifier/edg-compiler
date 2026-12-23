//type:fp
//options:--c23 --remarks:--c23 --diag_warning=pp_value_wraps
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:2
//match_regex:line 10: (remark|warning): integer\s+wraparound
//match_regex:\A(?![\s\S]*error)
// 12/23/26  [GH #?]
//
// pp_value_wraps is a remark, shown with --remarks, and can be made a warning.
#if 0u - 1 > 0
#endif
int i;
