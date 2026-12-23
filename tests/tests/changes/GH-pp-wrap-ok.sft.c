//type:fp
//options:--c23 --diag_error=pp_value_wraps:--c23 --clang_version=210108 --diag_error=pp_value_wraps:--c17 --gnu_version=150000 --diag_error=pp_value_wraps:--c++20 --diag_error=pp_value_wraps:--c23 --clang_version=210108 --diag_error=pp_value_wraps -E
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:5
//match_regex:\A(?![\s\S]*(wraparound|error))
// 12/23/26  [GH #?]
//
// What pp_value_wraps does not report: arithmetic whose result is the
// mathematical one, and operands that are not evaluated.
#define MIN (-9223372036854775807 - 1)
#define MAX 9223372036854775807
// Results that fit.
#if -0u != 0 || ~0u == 0 || ~0 != -1 || +MIN > 0 || MAX - 1 + 1 != MAX
#error
#endif
#if (18446744073709551615u >> 1) == 0 || (1u << 63) == 0 || (1 << 62) == 0
#error
#endif
#if (-1 >> 1) != -1 || (0 << 63) != 0 || MIN / 1 > 0 || MIN % 1 != 0
#error
#endif
#if 18446744073709551615u == 0 || 0xFFFFFFFFFFFFFFFF == 0 || MAX < 0
#error
#endif
#if 'a' - 'b' >= 0 || '\xff' >= 0 || 'z' * 'z' * 'z' * 'z' < 0
#error
#endif
// Conversions that do not change the value.
#if 1 + 1u != 2 || 'a' + 0u == 0 || -1 && 0u
#error
#endif
// Operands that are not evaluated, at any depth.
#if 0 && (0u - 1)
#endif
#if 1 || (0u - 1)
#endif
#if 0 ? 0u - 1 : 0
#endif
#if 1 ? 0 : 0u - 1
#endif
#if 0 && (1 || (0u - 1))
#endif
#if 0 ? (1 ? 0u - 1 : 2) : 0
#endif
#if 0 && -1 > 0u
#endif
#if 0 && (MAX + 1) && -MIN && (MIN % -1) && (1 << 64) && (1 / 0)
#endif
// A literal that does not fit its type is not reported by itself: what the
// front end reads there is the value as written.  (It is an error in the
// standard C++ modes.)
#ifndef __cplusplus
#if 18446744073709551616u == 0 || 99999999999999999999999 == 0
#error
#endif
#if 0x10000000000000000 == 0 || 9223372036854775808 < 0
#error
#endif
#if 0 && 18446744073709551616u
#endif
#endif
#if defined(UNDEFINED_NAME) && (UNDEFINED_NAME - 1u)
#endif
// The operand of "?:" that is not selected is converted to the type of the
// result, but not evaluated.
#if (0 ? -1 : 0u) > 0
#error
#endif
#if (1 ? 0u : -1) > 0
#error
#endif
// Groups that are not evaluated.
#if 1
#elif 0u - 1
#endif
#if 0
#if 0u - 1
#endif
#endif
int i;
