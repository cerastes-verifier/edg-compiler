//type:fp
//options_all:--c++20 --clang_version=210108 --list_preprocessing_events
//remark:[GH #?] Every attribute that is not registered raises an event, also one that is not kept
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
// 12/23/26  [GH #?]
//
// The attributes of the positions in which the front end keeps nothing (or keeps what a program that reads the IL does
// not look at), written with three attributes it does not register: each raises its event, in source order, and no
// other line raises one.
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: standard attribute omp::directive at line 13 column 3\npreprocessing event: standard attribute nosuch::attr at line 15 column 3\npreprocessing event: standard attribute omp::directive at line 17 column 18\npreprocessing event: standard attribute nosuch::attr at line 19 column 18\npreprocessing event: standard attribute omp::directive at line 21 column 15\npreprocessing event: standard attribute nosuch::attr at line 23 column 15\npreprocessing event: standard attribute omp::directive at line 25 column 16\npreprocessing event: standard attribute nosuch::attr at line 27 column 16\npreprocessing event: standard attribute omp::directive at line 29 column 14\npreprocessing event: standard attribute nosuch::attr at line 31 column 14\npreprocessing event: standard attribute omp::directive at line 33 column 16\npreprocessing event: standard attribute gnu::constructor at line 35 column 16\npreprocessing event: standard attribute nosuch::attr at line 37 column 16\npreprocessing event: standard attribute omp::directive at line 39 column 3\npreprocessing event: standard attribute gnu::constructor at line 41 column 3\npreprocessing event: standard attribute nosuch::attr at line 43 column 3\npreprocessing event: standard attribute omp::directive at line 45 column 16\npreprocessing event: standard attribute gnu::constructor at line 47 column 16\npreprocessing event: standard attribute nosuch::attr at line 49 column 16\npreprocessing event: standard attribute omp::directive at line 51 column 27\npreprocessing event: standard attribute gnu::constructor at line 53 column 27\npreprocessing event: standard attribute nosuch::attr at line 55 column 27\npreprocessing event: standard attribute omp::directive at line 57 column 28\npreprocessing event: standard attribute gnu::constructor at line 59 column 28\npreprocessing event: standard attribute nosuch::attr at line 61 column 28\npreprocessing event: standard attribute omp::directive at line 63 column 30\npreprocessing event: standard attribute gnu::constructor at line 65 column 30\npreprocessing event: standard attribute nosuch::attr at line 67 column 30\npreprocessing event: standard attribute omp::directive at line 69 column 13\npreprocessing event: standard attribute gnu::constructor at line 71 column 13\npreprocessing event: standard attribute nosuch::attr at line 73 column 13\npreprocessing event: standard attribute omp::directive at line 75 column 3\npreprocessing event: standard attribute gnu::constructor at line 77 column 3\npreprocessing event: standard attribute nosuch::attr at line 79 column 3\npreprocessing event: standard attribute omp::directive at line 81 column 3\npreprocessing event: standard attribute gnu::constructor at line 83 column 3\npreprocessing event: standard attribute nosuch::attr at line 85 column 3\npreprocessing event: standard attribute omp::directive at line 87 column 3\npreprocessing event: standard attribute gnu::constructor at line 89 column 3\npreprocessing event: standard attribute nosuch::attr at line 91 column 3\npreprocessing event: standard attribute omp::directive at line 93 column 25\npreprocessing event: standard attribute gnu::constructor at line 95 column 25\npreprocessing event: standard attribute nosuch::attr at line 97 column 25\npreprocessing event: standard attribute omp::directive at line 99 column 3\npreprocessing event: standard attribute gnu::constructor at line 101 column 3\npreprocessing event: standard attribute nosuch::attr at line 103 column 3\npreprocessing event: standard attribute omp::directive at line 105 column 14\npreprocessing event: standard attribute gnu::constructor at line 107 column 14\npreprocessing event: standard attribute nosuch::attr at line 109 column 14\npreprocessing event: standard attribute omp::directive at line 111 column 3\npreprocessing event: standard attribute gnu::constructor at line 113 column 3\npreprocessing event: standard attribute nosuch::attr at line 115 column 3\npreprocessing event: standard attribute omp::directive at line 117 column 20\npreprocessing event: standard attribute gnu::constructor at line 119 column 20\npreprocessing event: standard attribute nosuch::attr at line 121 column 20\npreprocessing event: standard attribute omp::directive at line 123 column 17\npreprocessing event: standard attribute gnu::constructor at line 125 column 17\npreprocessing event: standard attribute nosuch::attr at line 127 column 17\npreprocessing event: standard attribute omp::directive at line 129 column 24\npreprocessing event: standard attribute gnu::constructor at line 131 column 24\npreprocessing event: standard attribute nosuch::attr at line 133 column 24\npreprocessing event: standard attribute omp::directive at line 135 column 18\npreprocessing event: standard attribute gnu::constructor at line 137 column 18\npreprocessing event: standard attribute nosuch::attr at line 139 column 18\npreprocessing event: standard attribute omp::directive at line 141 column 30\npreprocessing event: standard attribute gnu::constructor at line 143 column 30\npreprocessing event: standard attribute nosuch::attr at line 145 column 30\npreprocessing event: alignment attribute alignas at line 146 column 18\npreprocessing event: GNU attribute mode at line 147 column 36\npreprocessing event: GNU attribute visibility at line 148 column 26\npreprocessing event: GNU attribute nosuch_attr at line 149 column 37\npreprocessing event: GNU attribute nosuch_x at line 150 column 16\npreprocessing event: standard attribute gnu::constructor at line 151 column 29\n(?![\s\S]*preprocessing event:)
//
// attribute-declaration, file scope
[[omp::directive(parallel)]];
// attribute-declaration, file scope
[[nosuch::attr(1)]];
// namespace scope
namespace N3 { [[omp::directive(parallel)]]; }
// namespace scope
namespace N4 { [[nosuch::attr(1)]]; }
// unnamed namespace
namespace { [[omp::directive(parallel)]]; }
// unnamed namespace
namespace { [[nosuch::attr(1)]]; }
// braced linkage specification
extern "C" { [[omp::directive(parallel)]]; }
// braced linkage specification
extern "C" { [[nosuch::attr(1)]]; }
// linkage specification without braces
extern "C" [[omp::directive(parallel)]];
// linkage specification without braces
extern "C" [[nosuch::attr(1)]];
// class scope
struct S11 { [[omp::directive(parallel)]]; int m; };
// class scope
struct S12 { [[gnu::constructor]]; int m; };
// class scope
struct S13 { [[nosuch::attr(1)]]; int m; };
// before static_assert
[[omp::directive(parallel)]] static_assert(1, "");
// before static_assert
[[gnu::constructor]] static_assert(1, "");
// before static_assert
[[nosuch::attr(1)]] static_assert(1, "");
// before static_assert in a block
void f17() { [[omp::directive(parallel)]] static_assert(1, ""); }
// before static_assert in a block
void f18() { [[gnu::constructor]] static_assert(1, ""); }
// before static_assert in a block
void f19() { [[nosuch::attr(1)]] static_assert(1, ""); }
// using enum
enum class E20 { a20 }; [[omp::directive(parallel)]] using enum E20;
// using enum
enum class E21 { a21 }; [[gnu::constructor]] using enum E21;
// using enum
enum class E22 { a22 }; [[nosuch::attr(1)]] using enum E22;
// using directive
namespace U23 { int y; } [[omp::directive(parallel)]] using namespace U23;
// using directive
namespace U24 { int y; } [[gnu::constructor]] using namespace U24;
// using directive
namespace U25 { int y; } [[nosuch::attr(1)]] using namespace U25;
// using declaration
namespace V26 { int y26; } [[omp::directive(parallel)]] using V26::y26;
// using declaration
namespace V27 { int y27; } [[gnu::constructor]] using V27::y27;
// using declaration
namespace V28 { int y28; } [[nosuch::attr(1)]] using V28::y28;
// namespace
namespace [[omp::directive(parallel)]] W29 { }
// namespace
namespace [[gnu::constructor]] W30 { }
// namespace
namespace [[nosuch::attr(1)]] W31 { }
// before a linkage specification
[[omp::directive(parallel)]] extern "C" int g32(void);
// before a linkage specification
[[gnu::constructor]] extern "C" int g33(void);
// before a linkage specification
[[nosuch::attr(1)]] extern "C" int g34(void);
// before a braced linkage specification
[[omp::directive(parallel)]] extern "C" { int y35; }
// before a braced linkage specification
[[gnu::constructor]] extern "C" { int y36; }
// before a braced linkage specification
[[nosuch::attr(1)]] extern "C" { int y37; }
// before a class definition
[[omp::directive(parallel)]] struct C38 { int m; };
// before a class definition
[[gnu::constructor]] struct C39 { int m; };
// before a class definition
[[nosuch::attr(1)]] struct C40 { int m; };
// after a class definition
struct D41 { int m; } [[omp::directive(parallel)]];
// after a class definition
struct D42 { int m; } [[gnu::constructor]];
// after a class definition
struct D43 { int m; } [[nosuch::attr(1)]];
// before a forward declaration
[[omp::directive(parallel)]] struct F44;
// before a forward declaration
[[gnu::constructor]] struct F45;
// before a forward declaration
[[nosuch::attr(1)]] struct F46;
// after a forward declaration
struct G47 [[omp::directive(parallel)]];
// after a forward declaration
struct G48 [[gnu::constructor]];
// after a forward declaration
struct G49 [[nosuch::attr(1)]];
// before an enumeration
[[omp::directive(parallel)]] enum H50 { h50 };
// before an enumeration
[[gnu::constructor]] enum H51 { h51 };
// before an enumeration
[[nosuch::attr(1)]] enum H52 { h52 };
// after an enumeration
enum I53 { i53 } [[omp::directive(parallel)]];
// after an enumeration
enum I54 { i54 } [[gnu::constructor]];
// after an enumeration
enum I55 { i55 } [[nosuch::attr(1)]];
// on (void)
void v56(void [[omp::directive(parallel)]]);
// on (void)
void v57(void [[gnu::constructor]]);
// on (void)
void v58(void [[nosuch::attr(1)]]);
// type-id of sizeof
int s59 = sizeof(int [[omp::directive(parallel)]]);
// type-id of sizeof
int s60 = sizeof(int [[gnu::constructor]]);
// type-id of sizeof
int s61 = sizeof(int [[nosuch::attr(1)]]);
// type-id of a cast
int c62 = (int [[omp::directive(parallel)]])1;
// type-id of a cast
int c63 = (int [[gnu::constructor]])1;
// type-id of a cast
int c64 = (int [[nosuch::attr(1)]])1;
// type-id of static_cast
int sc65 = static_cast<int [[omp::directive(parallel)]]>(1);
// type-id of static_cast
int sc66 = static_cast<int [[gnu::constructor]]>(1);
// type-id of static_cast
int sc67 = static_cast<int [[nosuch::attr(1)]]>(1);
using A1 = int * alignas(16);
int m1 = sizeof(int __attribute__((mode(__QI__))));
namespace __attribute__((visibility("default"))) X1 { }
int m2 = alignof(int __attribute__((nosuch_attr)));
__attribute__((nosuch_x));
namespace Y1 { [[using gnu: constructor]] void y1() {} }
