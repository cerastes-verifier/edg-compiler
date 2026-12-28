//type:fp
//options:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] A node whose operand was written as a type says so
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: char \[101\]\n
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: char \[102\]\n
//match_regex:kind:\s+enk_alignof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: char \[103\]\n
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: int \[104\]\n
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: short \[105\]\n
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: char \[106\]\n
//match_regex:kind:\s+enk_alignof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: int \[107\]\n
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: long \[108\]\n
//match_regex:\A(?![\s\S]*?is_written_type:\s+FALSE\ntype:\s+(?:file|func)-scope type#\d+: char \[106\]\n)
//match_regex:\A(?![\s\S]*?is_written_type:\s+FALSE\ntype:\s+(?:file|func)-scope type#\d+: int \[107\]\n)
//match_regex:\A(?![\s\S]*?is_written_type:\s+FALSE\ntype:\s+(?:file|func)-scope type#\d+: long \[108\]\n)
//
// A node whose is_type is TRUE holds a written type only where its
// is_written_type is TRUE.  An operand that is a compound literal has its
// type alone recorded, as before; that type is written in front of the
// initializer, so it says TRUE.
// 12/28/26  [GH #?]

void f(int n) {
  enum { A = sizeof(char[101]) };
  struct L { char m[sizeof(char[102])]; } l;
  enum { B = alignof(char[103]) };
  enum { C = sizeof(char[106]){0} };
  enum { D = alignof(int[107]){0} };
  enum { E = sizeof(long[108]){0} + 1 };
}
template<class T> void t() {
  enum { F = sizeof(T[104]) };
  unsigned long u = sizeof(short[105]);
}
template void t<int>();

/* @filter
file-scope expr-node [kind==enk_sizeof || kind==enk_alignof]
  kind, is_type, is_written_type, type
func-scope expr-node [kind==enk_sizeof || kind==enk_alignof]
  kind, is_type, is_written_type, type
 */
