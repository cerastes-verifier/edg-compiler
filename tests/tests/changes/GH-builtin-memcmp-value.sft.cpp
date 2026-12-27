//type:fp
//options:--c++20 --gnu_version=150000:--c++20 --clang_version=210108
//remark:[GH #?] __builtin_memcmp in a constant expression yields -1, 0 or 1
//cases:2
// 12/27/26  [GH #?]
// The value on void* operands was the one that the host's memcmp returned.
// The builtin is declared in the GNU and Clang modes.
constexpr int less = __builtin_memcmp("a", "z", 1);
constexpr int greater = __builtin_memcmp("z", "a", 1);
// The bytes compare as unsigned values.
constexpr int high = __builtin_memcmp("\x80", "\x01", 1);
constexpr int low = __builtin_memcmp("\x01", "\xff", 1);
// Equal prefixes, and nothing at all.
constexpr int prefix = __builtin_memcmp("abc", "abd", 2);
constexpr int empty = __builtin_memcmp("a", "z", 0);
// Literals of unequal lengths: the terminating null character is compared.
constexpr int shorter = __builtin_memcmp("abc", "abcd", 4);
constexpr int longer = __builtin_memcmp("abcd", "ab", 3);
static_assert(less == -1, "less");
static_assert(greater == 1, "greater");
static_assert(high == 1, "high");
static_assert(low == -1, "low");
static_assert(prefix == 0, "prefix");
static_assert(empty == 0, "empty");
static_assert(shorter == -1, "shorter");
static_assert(longer == 1, "longer");
int f() { return less + greater + high + low + prefix + shorter + longer; }
