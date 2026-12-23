//type:fp
//options_all:--c23 --clang_version=210108 --list_preprocessing_events
//remark:[GH #?] Every attribute that is not registered raises an event, also one that is not kept, in C23
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// The C23 counterpart of GH-pp-events-attributes.
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: standard attribute omp::directive at line 11 column 3\npreprocessing event: standard attribute gnu::constructor at line 13 column 3\npreprocessing event: standard attribute nosuch::attr at line 15 column 3\npreprocessing event: standard attribute omp::directive at line 17 column 17\npreprocessing event: standard attribute gnu::constructor at line 19 column 17\npreprocessing event: standard attribute nosuch::attr at line 21 column 17\npreprocessing event: standard attribute omp::directive at line 23 column 15\npreprocessing event: standard attribute gnu::constructor at line 25 column 15\npreprocessing event: standard attribute nosuch::attr at line 27 column 15\npreprocessing event: standard attribute omp::directive at line 29 column 3\npreprocessing event: standard attribute gnu::constructor at line 31 column 3\npreprocessing event: standard attribute nosuch::attr at line 33 column 3\npreprocessing event: standard attribute omp::directive at line 35 column 20\npreprocessing event: standard attribute gnu::constructor at line 37 column 20\npreprocessing event: standard attribute nosuch::attr at line 39 column 20\npreprocessing event: standard attribute omp::directive at line 41 column 3\npreprocessing event: standard attribute gnu::constructor at line 43 column 3\npreprocessing event: standard attribute nosuch::attr at line 45 column 3\npreprocessing event: standard attribute omp::directive at line 47 column 25\npreprocessing event: standard attribute gnu::constructor at line 49 column 25\npreprocessing event: standard attribute nosuch::attr at line 51 column 25\npreprocessing event: standard attribute omp::directive at line 53 column 3\npreprocessing event: standard attribute gnu::constructor at line 55 column 3\npreprocessing event: standard attribute nosuch::attr at line 57 column 3\npreprocessing event: standard attribute omp::directive at line 59 column 14\npreprocessing event: standard attribute gnu::constructor at line 61 column 14\npreprocessing event: standard attribute nosuch::attr at line 63 column 14\npreprocessing event: standard attribute omp::directive at line 65 column 3\npreprocessing event: standard attribute gnu::constructor at line 67 column 3\npreprocessing event: standard attribute nosuch::attr at line 69 column 3\npreprocessing event: standard attribute omp::directive at line 71 column 20\npreprocessing event: standard attribute gnu::constructor at line 73 column 20\npreprocessing event: standard attribute nosuch::attr at line 75 column 20\npreprocessing event: standard attribute omp::directive at line 77 column 17\npreprocessing event: standard attribute gnu::constructor at line 79 column 17\npreprocessing event: standard attribute nosuch::attr at line 81 column 17\npreprocessing event: standard attribute omp::directive at line 83 column 24\npreprocessing event: standard attribute gnu::constructor at line 85 column 24\npreprocessing event: standard attribute nosuch::attr at line 87 column 24\npreprocessing event: standard attribute omp::directive at line 89 column 31\npreprocessing event: standard attribute gnu::constructor at line 91 column 31\npreprocessing event: standard attribute nosuch::attr at line 93 column 31\npreprocessing event: standard attribute omp::directive at line 95 column 32\npreprocessing event: standard attribute gnu::constructor at line 97 column 32\npreprocessing event: standard attribute nosuch::attr at line 99 column 32\npreprocessing event: GNU attribute mode at line 100 column 36\npreprocessing event: GNU attribute constructor at line 101 column 16\npreprocessing event: alignment attribute _Alignas at line 102 column 18\npreprocessing event: alignment attribute _Alignas at line 103 column 1\npreprocessing event: alignment attribute _Alignas at line 104 column 1\n(?![\s\S]*preprocessing event:)
//
// attribute-declaration, file scope
[[omp::directive(parallel)]];
// attribute-declaration, file scope
[[gnu::constructor]];
// attribute-declaration, file scope
[[nosuch::attr(1)]];
// after __extension__
__extension__ [[omp::directive(parallel)]];
// after __extension__
__extension__ [[gnu::constructor]];
// after __extension__
__extension__ [[nosuch::attr(1)]];
// structure member list
struct S7 { [[omp::directive(parallel)]]; int m; };
// structure member list
struct S8 { [[gnu::constructor]]; int m; };
// structure member list
struct S9 { [[nosuch::attr(1)]]; int m; };
// before static_assert
[[omp::directive(parallel)]] static_assert(1, "");
// before static_assert
[[gnu::constructor]] static_assert(1, "");
// before static_assert
[[nosuch::attr(1)]] static_assert(1, "");
// before static_assert in a block
void f13(void) { [[omp::directive(parallel)]] static_assert(1, ""); }
// before static_assert in a block
void f14(void) { [[gnu::constructor]] static_assert(1, ""); }
// before static_assert in a block
void f15(void) { [[nosuch::attr(1)]] static_assert(1, ""); }
// before a structure definition
[[omp::directive(parallel)]] struct C16 { int m; };
// before a structure definition
[[gnu::constructor]] struct C17 { int m; };
// before a structure definition
[[nosuch::attr(1)]] struct C18 { int m; };
// after a structure definition
struct D19 { int m; } [[omp::directive(parallel)]];
// after a structure definition
struct D20 { int m; } [[gnu::constructor]];
// after a structure definition
struct D21 { int m; } [[nosuch::attr(1)]];
// before a forward declaration
[[omp::directive(parallel)]] struct F22;
// before a forward declaration
[[gnu::constructor]] struct F23;
// before a forward declaration
[[nosuch::attr(1)]] struct F24;
// after a forward declaration
struct G25 [[omp::directive(parallel)]];
// after a forward declaration
struct G26 [[gnu::constructor]];
// after a forward declaration
struct G27 [[nosuch::attr(1)]];
// before an enumeration
[[omp::directive(parallel)]] enum H28 { h28 };
// before an enumeration
[[gnu::constructor]] enum H29 { h29 };
// before an enumeration
[[nosuch::attr(1)]] enum H30 { h30 };
// after an enumeration
enum I31 { i31 } [[omp::directive(parallel)]];
// after an enumeration
enum I32 { i32 } [[gnu::constructor]];
// after an enumeration
enum I33 { i33 } [[nosuch::attr(1)]];
// on (void)
void v34(void [[omp::directive(parallel)]]);
// on (void)
void v35(void [[gnu::constructor]]);
// on (void)
void v36(void [[nosuch::attr(1)]]);
// type-name of sizeof
int s37 = sizeof(int [[omp::directive(parallel)]]);
// type-name of sizeof
int s38 = sizeof(int [[gnu::constructor]]);
// type-name of sizeof
int s39 = sizeof(int [[nosuch::attr(1)]]);
// type-name of a cast
void c40(void) { (void)(int [[omp::directive(parallel)]])1; }
// type-name of a cast
void c41(void) { (void)(int [[gnu::constructor]])1; }
// type-name of a cast
void c42(void) { (void)(int [[nosuch::attr(1)]])1; }
// compound literal
void cl43(void) { (void)(int [[omp::directive(parallel)]]){0}; }
// compound literal
void cl44(void) { (void)(int [[gnu::constructor]]){0}; }
// compound literal
void cl45(void) { (void)(int [[nosuch::attr(1)]]){0}; }
int m1 = sizeof(int __attribute__((mode(__QI__))));
__attribute__((constructor));
void blk(void) { alignas(16); }
alignas(8) int a8;
_Alignas(8) int b8;
