//type:fp
//options:--microsoft --c++20
//options_all:--list_preprocessing_events
//remark:[GH #?] Preprocessing events: the Microsoft __pragma operator
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//cases:1
//match_regex:\A(?![\s\S]*(preprocessing event:[\s\S]*){5})[\s\S]*preprocessing event: __pragma at line 13 column 1, lparen line 13 column 9(?: written at [^,\n]*?)?, tokens line 13 column 10(?: written at [^,\n]*?)? to line 13 column 22(?: written at [^,\n]*?)?, rparen line 13 column 23(?: written at [^,\n]*?)? in \[\]\npreprocessing event: __pragma at line 15 column 1, lparen line 15 column 1(?: written at [^,\n]*?)?, tokens line 15 column 1(?: written at [^,\n]*?)? to line 15 column 1(?: written at [^,\n]*?)?, rparen line 15 column 1(?: written at [^,\n]*?)? in \[POP \(line 15 column 1; defined at line 14 column 9\)\]\npreprocessing event: __pragma at line 16 column 1, lparen line 16 column 1(?: written at [^,\n]*?)?, tokens line 16 column 1(?: written at [^,\n]*?)? to line 16 column 1(?: written at [^,\n]*?)?, rparen line 16 column 1(?: written at [^,\n]*?)? in \[ID \(line 16 column 1; defined at line 12 column 9\), ANN \(line 16 column 1; defined at line 11 column 9\)\]\npreprocessing event: __pragma at line 17 column 1, lparen line 17 column 1(?: written at [^,\n]*?)?, tokens line 17 column 1(?: written at [^,\n]*?)? to line 17 column 1(?: written at [^,\n]*?)?, rparen line 17 column 1(?: written at [^,\n]*?)? in \[ID \(line 17 column 1; defined at line 12 column 9\), POP \(line 17 column 1; defined at line 14 column 9\)\]\n
// 12/23/26  [GH #?]
// The Microsoft __pragma operator, directly, in a macro and in an argument.
#define ANN(e) e
#define ID(x) x
__pragma(warning(push))
#define POP __pragma(warning(pop))
POP
ID(ANN(__pragma(warning(push))))
ID(POP)
