//type:fp
//options:--c++20 --clang_version=210108
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//remark:[GH #?] A template instance keeps the mark of a written type
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//require:RECORD_BACKING_EXPRS_WITH_IL_LOWERING 1
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: int \[101\]\n
//match_regex:kind:\s+enk_alignof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: int \[102\]\n
//match_regex:kind:\s+enk_sizeof\n(?:[^\n]+\n)*?is_written_type:\s+TRUE\ntype:\s+(?:file|func)-scope type#\d+: int \[103\]\n
//match_regex:\A(?![\s\S]*?is_written_type:\s+FALSE\ntype:\s+(?:file|func)-scope type#\d+: int \[103\]\n)
//
// The argument of a registered attribute of a function template is not scanned
// again for an instance: the operator is substituted into, and the instance's
// node takes the mark of a written type from the constant that stands for it in
// the template.  An operand that is a compound literal is marked too: its
// type is written in front of the initializer.
// 12/28/26  [GH #?]

template <class T> [[edg::requires(sizeof(T[101]) > 1)]] void f(T) {}
template <class T> [[edg::requires(alignof(T[102]) > 1)]] void g(T) {}
template <class T> [[edg::requires(sizeof(T[103]){} > 1)]] void h(T) {}
void use() { f(1); g(2); h(3); }

/* @filter
file-scope expr-node [kind==enk_sizeof || kind==enk_alignof]
  kind, is_type, is_written_type, type
func-scope expr-node [kind==enk_sizeof || kind==enk_alignof]
  kind, is_type, is_written_type, type
 */
