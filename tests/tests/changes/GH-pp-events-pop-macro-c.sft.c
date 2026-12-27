//type:fp
//options:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--list_preprocessing_events
//remark:[GH #?] Preprocessing events: a macro restored by pop_macro
//cases:2
//match_regex:\A(?![\s\S]*(preprocessing event:[\s\S]*){3})[\s\S]*preprocessing event: __COUNTER__ at line 18 column 9 in \[KEPT \(line 18 column 9; defined at line 14 column 9\)\]\npreprocessing event: __COUNTER__ at line 26 column 9 in \[GONE \(line 26 column 9; defined at line 21 column 9\)\]\n
//
// The chain of an event gives the position of each macro's definition; after a
// pop_macro it is the position of the definition that the pop restored.
// 12/27/26  [GH #?]

// A macro that was redefined between a push and a pop is restored with the
// position of its first definition.
#define KEPT __COUNTER__
#pragma push_macro("KEPT")
#define KEPT 0
#pragma pop_macro("KEPT")
int a = KEPT;

// The same after the redefinition was undefined.
#define GONE __COUNTER__
#pragma push_macro("GONE")
#define GONE 0
#undef GONE
#pragma pop_macro("GONE")
int b = GONE;
