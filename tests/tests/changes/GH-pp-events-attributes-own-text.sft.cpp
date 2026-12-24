//type:fp
//options_all:--c++20 --clang_version=210108 --list_preprocessing_events
//remark:[GH #?] An attribute in the front end's own text raises no event (C++20)
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:DO_IL_LOWERING 1
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: GNU attribute noreturn at line 15 column 16\npreprocessing event: standard attribute noreturn at line 16 column 3\npreprocessing event: GNU attribute noreturn at line 18 column 16\npreprocessing event: GNU attribute noreturn at line 20 column 16\npreprocessing event: GNU attribute noreturn at line 21 column 16\n(?![\s\S]*preprocessing event:)
// 12/23/26  [GH #?]
//
// The type of a builtin function such as _Exit or __builtin_trap holds "noreturn" and is read at the first use of the
// function: no attribute of the program.  A written "noreturn" raises its event, also on a declaration of _Exit, next
// to a call of __builtin_trap and where it is the first mention of the function.
void _Exit(int);
void g(void) { __builtin_trap(); }
void h(int x) { if (x) __builtin_unreachable(); }
__attribute__((noreturn)) void abort(void);
[[noreturn]] void _Exit(int);
// A call of the builtin beside a written attribute
__attribute__((noreturn)) void k(void) { __builtin_trap(); }
// The first mention of the builtin, with the attribute written
__attribute__((noreturn)) void __builtin_abort(void);
__attribute__((noreturn)) void m(void) { __builtin_abort(); }
