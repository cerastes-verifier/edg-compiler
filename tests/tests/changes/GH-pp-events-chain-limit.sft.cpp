//type:fp
//options:-E --c++20 --gnu_version=150000:-E --c++20 --clang_version=210108
//options_all:--list_preprocessing_events
//remark:[GH #?] Preprocessing events: a known limit of the chain, a separated function-like name
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//cases:2
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: __COUNTER__ at line 21 column 14 in \[\]\npreprocessing event: __COUNTER__ at line 31 column 1 in \[\]\npreprocessing event: _Pragma at line 31 column 75 in \[m4 \(line 31 column 75; defined at line 30 column 9\)\]\npreprocessing event: __COUNTER__ at line 32 column 1 in \[\]\npreprocessing event: __COUNTER__ at line 32 column 13 in \[\]\npreprocessing event: _Pragma at line 32 column 25 in \[m4 \(line 32 column 25; defined at line 30 column 9\)\]\npreprocessing event: __COUNTER__ at line 33 column 1 in \[m3 \(line 33 column 1; defined at line 29 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\)\]\npreprocessing event: __COUNTER__ at line 33 column 1 in \[m3 \(line 33 column 1; defined at line 29 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), __COUNTER__ \(line 33 column 1; defined at no position\)\]\npreprocessing event: _Pragma at line 33 column 1 in \[m3 \(line 33 column 1; defined at line 29 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), __COUNTER__ \(line 33 column 1; defined at no position\), __COUNTER__ \(line 33 column 1; defined at no position\), m4 \(line 33 column 1; defined at line 30 column 9\)\]\npreprocessing event: _Pragma at line 33 column 1 in \[m3 \(line 33 column 1; defined at line 29 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), __COUNTER__ \(line 33 column 1; defined at no position\), __COUNTER__ \(line 33 column 1; defined at no position\), m4 \(line 33 column 1; defined at line 30 column 9\)\]\npreprocessing event: _Pragma at line 33 column 1 in \[m3 \(line 33 column 1; defined at line 29 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), m0 \(line 33 column 1; defined at line 26 column 9\), __COUNTER__ \(line 33 column 1; defined at no position\), __COUNTER__ \(line 33 column 1; defined at no position\)\]\npreprocessing event: __COUNTER__ at line 33 column 42 in \[m0 \(line 33 column 42; defined at line 26 column 9\)\]\npreprocessing event: __COUNTER__ at line 33 column 42 in \[m0 \(line 33 column 42; defined at line 26 column 9\), __COUNTER__ \(line 33 column 42; defined at no position\), m0 \(line 33 column 42; defined at line 26 column 9\)\]\npreprocessing event: __COUNTER__ at line 33 column 42 in \[m0 \(line 33 column 42; defined at line 26 column 9\), __COUNTER__ \(line 33 column 42; defined at no position\), m0 \(line 33 column 42; defined at line 26 column 9\), __COUNTER__ \(line 33 column 42; defined at no position\), m1 \(line 33 column 42; defined at line 27 column 9\)\]\npreprocessing event: __COUNTER__ at line 34 column 4 in \[m0 \(line 34 column 4; defined at line 26 column 9\), m3 \(line 34 column 4; defined at line 29 column 9\), m4 \(line 34 column 4; defined at line 30 column 9\)\]\npreprocessing event: _Pragma at line 34 column 4 in \[m0 \(line 34 column 4; defined at line 26 column 9\), m3 \(line 34 column 4; defined at line 29 column 9\), m4 \(line 34 column 4; defined at line 30 column 9\)\]\npreprocessing event: __COUNTER__ at line 35 column 5 in \[m0 \(line 35 column 5; defined at line 26 column 9\), m4 \(line 35 column 5; defined at line 30 column 9\), H \(line 35 column 5; defined at line 25 column 9\)\]\npreprocessing event: _Pragma at line 35 column 5 in \[m0 \(line 35 column 5; defined at line 26 column 9\), m4 \(line 35 column 5; defined at line 30 column 9\), H \(line 35 column 5; defined at line 25 column 9\)\]\npreprocessing event: _Pragma at line 35 column 5 in \[m0 \(line 35 column 5; defined at line 26 column 9\), m4 \(line 35 column 5; defined at line 30 column 9\), H \(line 35 column 5; defined at line 25 column 9\)\]\npreprocessing event: _Pragma at line 35 column 43 in \[m4 \(line 35 column 43; defined at line 30 column 9\)\]\npreprocessing event: __COUNTER__ at line 36 column 1 in \[\]\npreprocessing event: __COUNTER__ at line 36 column 16 in \[m0 \(line 36 column 16; defined at line 26 column 9\)\]\npreprocessing event: _Pragma at line 37 column 1 in \[m4 \(line 37 column 1; defined at line 30 column 9\)\]\npreprocessing event: _Pragma at line 37 column 51 in \[m4 \(line 37 column 51; defined at line 30 column 9\)\]\n(?![\s\S]*preprocessing event:)
// 12/23/26  [GH #?]
//
// A KNOWN LIMIT of the chain of an event, pinned here: the expected output
// lists events whose chains lack a macro that decides whether they happen.
// A macro whose expansion separates the name of a function-like macro from its
// "(" does that.
//
// Reduced form: with ANN defined as it is, SWALLOW is not invoked and
// __COUNTER__ is expanded, with an empty chain.  Where ANN is empty, SWALLOW
// takes the parentheses and there is no event.
#define SWALLOW(x)
#define ANN sep
#define ID(x) SWALLOW x
int ID(ANN) (__COUNTER__) ;
// The program that the random test of the chain rule found.  The three events
// of the line that begins with "))" do not have m3 in their chain, and do not
// happen where m3 is empty (m1 then takes the text that follows it).
#define H _Pragma
#define m0(x) __COUNTER__ m1 x
#define m1(x)
#define m2(x)
#define m3(x, ...) m4 __VA_OPT__(m4 _Pragma("push_macro(\"Z\")"))
#define m4 _Pragma("push_macro(\"Z\")") (1)
__COUNTER__ (m1(_Pragma("push_macro(\"Z\")") (1)) m2(m1(z (1))) (m1() z)) m4  ;
__COUNTER__ __COUNTER__ m4  ;
m3(m1(z 1 m1((1))) m2, m0(m0(z) (1) m3)) m0(__COUNTER__ (m0((1) (1)) (1) z)) ;
m1 m0(m3(m0((1) (1)) m3((1)) (1),
)) (m0(m4 z H("push_macro(\"Z\")")) (m1)) m4 ;
__COUNTER__ m2 m0(z 1)  ;
m4 m1(__COUNTER__) m2(m2(m4 m0(__COUNTER__ (1)))) m4 ;
