//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] The origin of a constant: the string that a literal operator gets
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//cases:2
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+"lop_plain"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+"lop_plain"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+"lop_joined"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+"lop_joined"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+"lop_raw"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+"lop_raw"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+L"\\x6c\\x6f\\x70\\x5f\\x77\\x69\\x64\\x65"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+L"\\x6c\\x6f\\x70\\x5f\\x77\\x69\\x64\\x65"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+"lop_templ"\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+"lop_templ"\n))
//match_regex:^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:\s+cno_literal\n)(?=(?:[^\n]+\n)*?value:\s+"4061"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?value:\s+"4061"\n)(?:[^\n]+\n)+
//match_regex:^(?:file|func)-scope constant#\d+\n(?!(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+4062ULL\n)(?:[^\n]+\n)+
//match_regex:\A(?![\s\S]*?^(?:file|func)-scope constant#\d+\n(?=(?:[^\n]+\n)*?origin:)(?=(?:[^\n]+\n)*?integer_value:\s+4062ULL\n))
// 12/27/26  [GH #?]
//
// The string that a literal operator gets, and the one that the template
// argument of a literal operator template with a class-type parameter refers
// to, is the one that the token wrote: it records the origin, so a literal of
// the same text, shared with it, keeps its own.  The number that a numeric
// operator gets, and the spelling that a raw operator gets, record nothing.

typedef __SIZE_TYPE__ size_t;
constexpr const char *operator""_s(const char *p, size_t) { return p; }
constexpr int operator""_i(unsigned long long v) { return (int)v; }
constexpr int operator""_r(const char *p) { return p[0]; }
constexpr const wchar_t *operator""_w(const wchar_t *p, size_t) { return p; }
template<size_t N> struct CT {
  char d[N];
  constexpr CT(const char (&s)[N]) : d{} { for (size_t i = 0; i < N; ++i) d[i] = s[i]; }
};
template<CT c> constexpr int operator""_t() { return sizeof(c.d); }
const char *a1 = "lop_plain";
const char *v1 = "lop_plain"_s;
const char *a2 = "lop_joined";
const char *v2 = "lop_" "joined"_s;
const char *a3 = R"(lop_raw)";
const char *v3 = R"(lop_raw)"_s;
const wchar_t *a4 = L"lop_wide";
const wchar_t *v4 = L"lop_wide"_w;
const char *a5 = "lop_templ";
int v5 = "lop_templ"_t;
const char *a6 = "4061";
int v6 = 4061_r;
int v7 = 4062_i;

/* @filter
file-scope constant
  source_corresp/name, type, orig_type, expr, is_compound_literal,
  is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
func-scope constant
  source_corresp/name, type, orig_type, expr, is_compound_literal,
  is_named_constant_definition, origin, kind, integer_value, float_value, value,
  first_constant, last_constant
 */
