//type:fp
//options:--c++20 --microsoft:--c++20 --microsoft_version=1930
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: an enumerator truncated in place
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M1\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M1\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M2\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"N2\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"N2\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M3\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M4\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M4\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M5\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M5\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M6\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?\s*name:[^\n]*\"M6\"\n)(?=(?:[^\n]+\n)*?is_named_constant_definition:))
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?expr:))
// 12/27/26  [GH #?]
//
// M5: Microsoft mode truncates a value that does not fit the fixed type, in
// place; such an enumerator's definition holds no value of the field, and one
// that keeps its value holds "a literal".
enum T1 : signed char { M1 = 1000 };
enum T2 : unsigned char { M2 = 255, N2 };
enum T3 : unsigned char { M3 = 201 };
enum T4 : bool { M4 = 5 };
enum T5 : unsigned char { M5 = '\xff' };
enum T6 : signed char { M6 = 4294967295u };

/* @filter
file-scope constant
  source_corresp/name, type, orig_type, expr, nullptr_keyword, null_keyword,
  is_compound_literal, is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
func-scope constant
  source_corresp/name, type, orig_type, expr, nullptr_keyword, null_keyword,
  is_compound_literal, is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
 */
