//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//options_all:--preinclude pre.h --list_preprocessing_events
//remark:[GH #?] Preprocessing events: a file included by --preinclude
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//source_files:pre.h
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: __COUNTER__ at file pre\.h line 3 column 17 in \[PRE_COUNT \(file pre\.h line 3 column 17; defined at file pre\.h line 2 column 9\)\]\npreprocessing event: _Pragma at file pre\.h line 4 column 1, lparen file pre\.h line 4 column 8(?: written at [^,\n]*?)?, string file pre\.h line 4 column 9(?: written at [^,\n]*?)?, rparen file pre\.h line 4 column 18(?: written at [^,\n]*?)? in \[\]\npreprocessing event: __COUNTER__ at line 13 column 9 in \[PRE_COUNT \(line 13 column 9; defined at file pre\.h line 2 column 9\)\]\n(?![\s\S]*preprocessing event:)
// 12/23/26  [GH #?]
// The expansions that a file of the option --preinclude makes raise their
// events as any other, and a macro it defines is in the chain of an event with
// the position of its definition.
int x = PRE_COUNT;
