//type:fn
//options:--c23 --diag_error=pp_value_wraps:--c23 --clang_version=210108 --diag_error=pp_value_wraps:--c17 --gnu_version=150000 --diag_error=pp_value_wraps:--c23 --clang_version=210108 --diag_error=pp_value_wraps -E
//remark:[GH #?] A diagnostic for preprocessing arithmetic that wraps or overflows (pp_value_wraps)
//cases:4
//match_regex:line 47: error: integer\s+wraparound
//match_regex:line 49: error: integer\s+wraparound
//match_regex:line 51: error: integer\s+wraparound
//match_regex:line 53: error: integer\s+wraparound
//match_regex:line 55: error: integer\s+wraparound
//match_regex:line 60: error: integer\s+wraparound
//match_regex:line 62: error: integer\s+wraparound
//match_regex:line 64: error: integer\s+wraparound
//match_regex:line 66: error: integer\s+wraparound
//match_regex:line 68: error: integer\s+wraparound
//match_regex:line 70: error: integer\s+wraparound
//match_regex:line 72: error: integer\s+wraparound
//match_regex:line 76: error: integer\s+wraparound
//match_regex:line 78: error: integer\s+wraparound
//match_regex:line 80: error: integer\s+wraparound
//match_regex:line 82: error: integer\s+wraparound
//match_regex:line 87: error: integer\s+wraparound
//match_regex:line 89: error: integer\s+wraparound
//match_regex:line 91: error: integer\s+wraparound
//match_regex:line 95: error: integer\s+wraparound
//match_regex:line 97: error: integer\s+wraparound
//match_regex:line 101: error: integer\s+wraparound
//match_regex:line 103: error: integer\s+wraparound
//match_regex:line 106: error: integer\s+wraparound
//match_regex:line 109: error: integer\s+wraparound
//match_regex:line 111: error: integer\s+wraparound
//match_regex:line 115: error: integer\s+wraparound
//match_regex:line 117: error: integer\s+wraparound
//match_regex:line 119: error: integer\s+wraparound
//match_regex:line 121: error: integer\s+wraparound
//match_regex:line 123: error: integer\s+wraparound
//match_regex:line 126: error: integer\s+wraparound
//match_regex:^33 errors detected
// 12/23/26  [GH #?]
//
//
// Arithmetic of a preprocessing expression whose result is not the
// mathematical one: the value is used, in C with at most a warning.  With the
// diagnostic pp_value_wraps raised to an error, every such operation and
// conversion is reported.
#define MIN (-9223372036854775807 - 1)
// Unsigned addition, subtraction, multiplication, negation and left shift.
#if 0u - 1 > 0
#endif
#if 18446744073709551615u + 1 == 0
#endif
#if 0x8000000000000000u * 2 == 0
#endif
#if -1u > 0
#endif
#if (2u << 63) == 0
#endif
// Signed overflow (in C the value is used, with warning #61), also of "%",
// which has no warning, and signed left shifts into the sign bit, past it, or
// of a negative value.
#if 9223372036854775807 + 1 < 0
#endif
#if MIN / -1 < 0
#endif
#if MIN % -1 == 0
#endif
#if -MIN < 0
#endif
#if (1 << 63) < 0
#endif
#if (2 << 63) == 0
#endif
#if (-1 << 1) < 0
#endif
// Conversions that change a value, also where the value comes from "~", which
// gives no warning about the change of sign, and from a selected operand.
#if -1 > 0u
#endif
#if ~0 > 0u
#endif
#if (1 ? -1 : 0u) > 0
#endif
#if (0 ? 0u : -1) > 0
#endif
// A literal that does not fit its type is not reported by itself (see
// GH-pp-wrap-ok.sft.c); an operation or a conversion that changes the value
// of one is.
#if 99999999999999999999999 == 200376420520689663u
#endif
#if 18446744073709551616u < -1
#endif
#if 9223372036854775808 + 1 > 0
#endif
// Character constants are computed in int (gcc and clang use intmax_t), and
// char32_t constants in 32 bits.
#if 'z' * 'z' * 'z' * 'z' * 'z' != 0
#endif
#if U'\x10000' * U'\x10000' == 0
#endif
// defined, __LINE__, macros and __has_include give values like any other.
#define FEATURE
#if defined(FEATURE) - 2u > 0
#endif
#if __LINE__ - 100000u > 0
#endif
#define SUB(a, b) ((a) - (b))
#if SUB(0u, 1) > 0
#endif
#define ZERO 0u
#if ZERO - 1 > 0
#endif
#if __has_include(__FILE__) - 2u > 0
#endif
// An evaluated operand of "&&", "||" and "?:", and #elif after a group that
// was not taken.
#if 1 && (0u - 1)
#endif
#if 0 || (0u - 1)
#endif
#if 1 ? 0u - 1 : 0
#endif
#if (0u - 1) && 0
#endif
#if (0u - 1) - (0u - 2)
#endif
#if 0
#elif 0u - 1
#endif
int i;
