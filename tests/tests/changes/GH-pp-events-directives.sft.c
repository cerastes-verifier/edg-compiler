//type:fp
//options:--c17 --gnu_version=150000:--c23 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--list_preprocessing_events
//remark:[GH #?] Preprocessing events: a computed #include and #line (C)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:3
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: __COUNTER__ at line 18 column 10 in \[NAME \(line 18 column 10; defined at line 17 column 9\)\]\npreprocessing event: __COUNTER__ at line 24 column 16 in \[\]\npreprocessing event: __COUNTER__ at line 20 column 7 in \[\]\npreprocessing event: __COUNTER__ at line 2 column 9 in \[\]\n(?![\s\S]*preprocessing event:)
// 12/23/26  [GH #?]
//
// The expansion of __COUNTER__ in a computed #include and in a #line directive:
// each raises its event, and #line renumbers what follows.  The file includes
// itself.
#ifndef SELF
#define SELF
#define FILE_0 __FILE__
#define CAT(a, b) a ## b
#define NAME(n) CAT(FILE_, n)
#include NAME(__COUNTER__)
int x;
#line __COUNTER__
int a = __COUNTER__;
int main(void) { return a + included + x; }
#else
int included = __COUNTER__;
#endif
