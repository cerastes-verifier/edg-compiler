//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: the implicit carry in a long static list
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+254U\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+254U\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+253U\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+253U\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+44U\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+44U\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+97U\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+1U\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: unsigned char\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+1U\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: unsigned char\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+-4\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+-4\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+-3\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+98\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+1U\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: bool\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+1U\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: bool\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+255U\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+255U\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+-1\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: short\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+-1\n)(?=(?:[^\n]+\n)*?type:\s+(?:file|func)-scope type#\d+: short\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?integer_value:\s+18446744073709551615ULL\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+18446744073709551615ULL\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+4294967295LL\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?integer_value:\s+-1LL\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// A list of more than 1000 elements in static storage keeps no backing
// expression for an implicit conversion of a literal: the field stands
// alone there, and M5 carries it only where the value is unchanged.
#define TEN 7, 7, 7, 7, 7, 7, 7, 7, 7, 7
#define H TEN, TEN, TEN, TEN, TEN, TEN, TEN, TEN, TEN, TEN
#define K H, H, H, H, H, H, H, H, H, H, H
#define ZEN 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
#define ZH ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN, ZEN
#define K0 ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH, ZH
static unsigned char t1[] = {'\xfe', 4294967293u, 300, 'a', 1.0, K};
static int t2[] = {4294967292u, '\xfd', 'b', K};
static _Bool t3[] = {2, K0};
static unsigned char t4[] = {'\xff', 4294967295u, K};
static short t5[] = {4294967295u, K};
static unsigned long long t6[] = {'\xff', K};
static long long t7[] = {4294967295u, '\xff', K};

/* @filter
file-scope constant[integer_value==254U || integer_value==253U || integer_value==44U || integer_value==97U || integer_value==1U || integer_value==-4 || integer_value==-3 || integer_value==98 || integer_value==255U || integer_value==-1 || integer_value==-1LL || integer_value==18446744073709551615ULL || integer_value==4294967295LL]
  source_corresp/name, type, orig_type, expr, nullptr_keyword, null_keyword,
  is_compound_literal, is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
 */
