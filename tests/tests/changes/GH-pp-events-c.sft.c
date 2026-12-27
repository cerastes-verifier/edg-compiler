//type:fp
//options:--c17 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--list_preprocessing_events -DFROM_COMMAND_LINE=__COUNTER__
//remark:[GH #?] Preprocessing events: __COUNTER__ and pragma operators, by every route (C)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?![\s\S]*(preprocessing event:[\s\S]*){12})[\s\S]*preprocessing event: __COUNTER__ at line 19 column 10 in \[NEXT \(line 19 column 10; defined at line 18 column 9\)\]\npreprocessing event: __COUNTER__ at line 22 column 10 in \[CAT \(line 22 column 10; defined at line 21 column 9\)\]\npreprocessing event: _Pragma at line 26 column 10, lparen line 26 column 28(?: written at [^,\n]*?)?, string line 26 column 29(?: written at [^,\n]*?)?, rparen line 26 column 48(?: written at [^,\n]*?)? in \[CAT \(line 26 column 10; defined at line 21 column 9\)\]\npreprocessing event: __COUNTER__ at line 29 column 10 in \[VA \(line 29 column 10; defined at line 28 column 9\)\]\npreprocessing event: __COUNTER__ at line 31 column 10 in \[FROM_COMMAND_LINE \(line 31 column 10; defined at no position\)\]\npreprocessing event: __COUNTER__ at line 33 column 5 in \[\]\npreprocessing event: __COUNTER__ at line 59 column 17 in \[\]\npreprocessing event: __COUNTER__ at line 38 column 10 in \[SYSTEM_MACRO \(line 38 column 10; defined at line 60 column 9\)\]\npreprocessing event: __COUNTER__ at line 52 column 10 in \[\]\npreprocessing event: _Pragma at line 53 column 1, lparen line 53 column 8(?: written at [^,\n]*?)?, string line 53 column 9(?: written at [^,\n]*?)?, rparen line 53 column 28(?: written at [^,\n]*?)? in \[\]\npreprocessing event: __COUNTER__ at line 56 column 10 in \[TWICE \(line 56 column 10; defined at line 55 column 9\)\]\n
// 12/23/26  [GH #?]
//
// The preprocessing events (--list_preprocessing_events): every route by
// which __COUNTER__ or a pragma operator can be reached raises one, with the
// macro invocations it stands in.  The whole output is matched, so there is no
// event for the text that does not expand: an argument that is not used or is
// only an operand of "#" or "##", and a skipped group.
#ifndef IN_SYSTEM_HEADER
#define IN_SYSTEM_HEADER
// In a replacement list, directly.
#define NEXT __COUNTER__
int a1 = NEXT;
// The name formed by "##".
#define CAT(a, b) a##b
int a2 = CAT(__COUN, TER__);
// Text that "##" forms and the front end reads again.
#define N 1
enum { X1e = 0 };
int a3 = CAT(X, 1e+_Pragma)("push_macro(\"N\")") 0;
// __VA_OPT__.
#define VA(...) 0 __VA_OPT__(+ __COUNTER__)
int a4 = VA(x);
// A macro defined on the command line.
int a5 = FROM_COMMAND_LINE;
// A directive.
#if __COUNTER__ > 0
int a6;
#endif
// A system header, and one of its macros used here.
#include __FILE__
int a7 = SYSTEM_MACRO;
// No events.
#define UNUSED(x) 0
#define STRING(x) #x
#define GLUE(x) x##1
int b1 = UNUSED(__COUNTER__ + _Pragma("message(\"not run\")"));
const char *b2 = STRING(__COUNTER__);
enum { __COUNTER__1 = 0 };
int b3 = GLUE(__COUNTER__);
#if 0
int b4 = __COUNTER__;
_Pragma("message(\"not run\")")
#endif
// Outside any macro: an empty chain.
int a8 = __COUNTER__;
_Pragma("push_macro(\"N\")")
// An argument used twice is expanded once.
#define TWICE(x) x + x
int a9 = TWICE(__COUNTER__);
#else /* IN_SYSTEM_HEADER */
#pragma GCC system_header
int in_header = __COUNTER__;
#define SYSTEM_MACRO __COUNTER__
#endif /* IN_SYSTEM_HEADER */
