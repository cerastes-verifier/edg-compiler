//type:fp
//options:--c++20 --clang_version=210108:--c++20 --gnu_version=150000:--c++20
//options_all:-E --separate_pp_tokens
//remark:[GH #?] Preprocessing output with white space between all the tokens of an expansion (--separate_pp_tokens)
//cases:3
//match_regex:^n1 sizeof é$
//match_regex:^n2 sizeof é$
//match_regex:^n3 sizeof é x$
//match_regex:^n4 sizeof é$
//match_regex:^n5 a \\u00e9 b$
//match_regex:^n6 a é$
//match_regex:^n7 sizeof  é$
//match_regex:^n8  x é$
//match_regex:^p1 1 'c'$
//match_regex:^p2 R "r"$
//match_regex:^p3 'c' x$
//match_regex:^q1 0x1p \+ 1$
//match_regex:^q2 \. \*$
//match_regex:^q3 < :$
//match_regex:^q4 % :$
//match_regex:^q5 \+ \+ - -$
//match_regex:^r1 / / x$
//match_regex:^r2 / \* x\*/$
//match_regex:^r3 / /$
//match_regex:^r4 / /$
//match_regex:^r5 / /=$
//match_regex:^r6 < ::$
//match_regex:^r7 "//"$
//match_regex:^r8 ab /=$
//match_regex:^s1 é  F$
//match_regex:^s2 é f$
//match_regex:^s3 é f$
//match_regex:^s4 é f$
//match_regex:^t1 "s" _x$
//match_regex:^t2 < ::x$
//match_regex:^t3 \. \* R"\(a\)" x$
//match_regex:^t4 'c' _y$
// 12/23/26  [GH #?]
//
// The C++ companion of GH-pp-separate.sft.c, with suffixes of literals and raw strings.

#define ID(x) x
#define J(a, b) a b
#define M(a, b) a/**/b
#define P(a, b) a##b
#define Q(a, b, c) a##b##c
#define PLUS(x) +x
#define V(...) /##__VA_OPT__(/)
#define V2(...) __VA_OPT__(<)::
#define S(x) #x
#define XS(x) S(x)
#define F(a) a
#define f f

/* A UTF-8 letter or a universal character name after or before an expansion. */
n1 ID(sizeof)ID(é)
n2 ID(sizeof)é
n3 sizeof ID(é)x
n4 J(sizeof, é)
n5 ID(a)ID(\u00e9)b
n6 ID(a)/**/ID(é)
n7 ID(sizeof) ID(
é)
n8 ID(x
)é
/* A number, a prefix or a literal. */
p1 ID(1)ID('c')
p2 ID(R)"r"
p3 ID('c')ID(x)
/* Punctuators. */
q1 ID(0x1p)ID(+)1
q2 ID(.)ID(*)
q3 ID(<)ID(:)
q4 ID(%)ID(:)
q5 PLUS(+) ID(-)-
/* A concatenation that gives no token: the front end reads two. */
r1 P(/, /)x
r2 P(/, *)x*/
r3 Q(/, , /)
r4 V(1)
r5 P(/, /=)
r6 V2(1)
r7 XS(P(/, /))
r8 P(a, b) P(/, =)
/* The name of a macro that is not expanded. */
s1 é F
s2 é f
s3 ID(é)f
s4 é P(f, )
t1 ID("s")_x
t2 ID(<)::x
t3 ID(.)ID(*) ID(R"(a)")x
t4 ID('c')_y
