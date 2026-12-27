//type:fp
//options:--c17 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--list_preprocessing_events -DNEXT=__COUNTER__
//remark:[GH #?] Preprocessing events: the chain of macro invocations (C)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*(preprocessing event:[\s\S]*){10})[\s\S]*preprocessing event: __COUNTER__ at line 18 column 10 in \[W \(line 18 column 10; defined at line 17 column 9\), ANN \(line 18 column 10; defined at line 13 column 9\)\]\npreprocessing event: _Pragma at line 21 column 1, lparen line 21 column 1(?: written at [^,\n]*?)?, string line 21 column 1(?: written at [^,\n]*?)?, rparen line 21 column 1(?: written at [^,\n]*?)? in \[ID \(line 21 column 1; defined at line 14 column 9\), ANN \(line 21 column 1; defined at line 13 column 9\)\]\npreprocessing event: _Pragma at line 24 column 1, lparen line 24 column 1(?: written at [^,\n]*?)?, string line 24 column 1(?: written at [^,\n]*?)?, rparen line 24 column 1(?: written at [^,\n]*?)? in \[ID \(line 24 column 1; defined at line 14 column 9\), ANN \(line 24 column 1; defined at line 13 column 9\), P \(line 24 column 1; defined at line 23 column 9\)\]\npreprocessing event: __COUNTER__ at line 27 column 10 in \[ID \(line 27 column 10; defined at line 14 column 9\), ANN \(line 27 column 10; defined at line 13 column 9\), F \(line 27 column 10; defined at line 26 column 9\)\]\npreprocessing event: __COUNTER__ at line 30 column 10 in \[ANN \(line 30 column 10; defined at line 13 column 9\), G \(line 30 column 10; defined at line 29 column 9\)\]\npreprocessing event: __COUNTER__ at line 33 column 10 in \[OPT \(line 33 column 10; defined at line 32 column 9\), ANN \(line 33 column 10; defined at line 13 column 9\)\]\npreprocessing event: __COUNTER__ at line 34 column 10 in \[ID \(line 34 column 10; defined at line 14 column 9\), ID \(line 34 column 10; defined at line 14 column 9\)\]\npreprocessing event: _Pragma at line 37 column 1, lparen line 37 column 8(?: written at [^,\n]*?)?, string line 37 column 9(?: written at [^,\n]*?)?, rparen line 37 column 29(?: written at [^,\n]*?)? in \[STR \(line 37 column 9; defined at line 36 column 9\)\]\npreprocessing event: __COUNTER__ at line 39 column 23 in \[NEXT \(line 39 column 23; defined at no position\)\]\n
// 12/23/26  [GH #?]
//
// The chain of a preprocessing event holds every macro invocation whose
// expansion can have contributed, removed or enabled the event.  ANN stands
// for a macro that the embedding program looks for.
#define ANN(e) e
#define ID(x) x
#define N 1
// The macro that writes ANN is outside it.
#define W(x) ANN(__COUNTER__ >= 0)
int a1 = W(1);
// A pragma operator that was left as an identifier in an argument runs when
// the replacement is scanned again, after ANN has returned.
ID(ANN(_Pragma("push_macro(\"N\")")))
// The same through an object-like macro, and with the operand after it.
#define P _Pragma
ID(ANN(P)("pop_macro(\"N\")"))
// A name left at the end of an argument and invoked later.
#define F() __COUNTER__
int a2 = ID(ANN(F))();
// An argument of a name formed inside ANN but written after it.
#define G(x) x
int a3 = ANN(G)(__COUNTER__);
// An argument of an argument, and __VA_OPT__ enabled by ANN.
#define OPT(...) 0 __VA_OPT__(+ __COUNTER__)
int a4 = OPT(ANN(1));
int a5 = ID(ID(__COUNTER__));
// The operand of a pragma operator.
#define STR(x) #x
_Pragma(STR(push_macro("N")))
// A macro invoked before is not in the chain of a later event.
int a6 = ID(ANN(1)) + NEXT;
