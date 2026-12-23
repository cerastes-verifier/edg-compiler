//type:fp
//options:--c23 --clang_version=210108:--c23 --gnu_version=150000
//options_all:-E
//remark:[GH #?] Preprocessing output with white space between all the tokens of an expansion (--separate_pp_tokens)
//cases:2
//match_regex:^n1 sizeofé$
//match_regex:^n3 sizeof éx$
//match_regex:^p1 1'c'$
//match_regex:^q1 0x1p\+1$
//match_regex:^r1 //x$
//match_regex:^r2 /\*x\*/$
//match_regex:^r5 //=$
//match_regex:^s3 éf$
// 12/23/26  [GH #?]
//
// Without the option the output is what it was: the companion of GH-pp-separate.sft.c.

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
