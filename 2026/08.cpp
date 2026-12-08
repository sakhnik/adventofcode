#include <iostream>
#include <algorithm>
#include <cstdint>
#include <cassert>

using namespace std;

using u64 = uint64_t;
using u128 = __uint128_t;

string Solve(string seed, size_t start, size_t len)
{
    for (int i = 0; seed.size() < start + len; ++i) {
        string s = seed.substr(i, i + 1);
        reverse(s.begin(), s.end());
        seed += s;
    }
    return seed.substr(start - 1, len);
}

u128 Len(u64 n, u64 seedSize)
{
    return (u128)seedSize + (u128)n * (n + 1) / 2;
}

char GetChar(const string &seed, u64 p)
{
    while (p >= seed.size()) {
        u64 hi = 1;
        while (Len(hi, seed.size()) <= p) {
            hi *= 2;
        }

        u64 lo = hi / 2;
        while (lo < hi) {
            u64 mid = lo + (hi - lo) / 2;

            if (Len(mid, seed.size()) > p)
                hi = mid;
            else
                lo = mid + 1;
        }

        u64 n = lo;
        u64 prevLen = Len(n - 1, seed.size());
        u64 off = p - prevLen;
        p = 2 * n - 2 - off;
    }

    return seed[p];
}

string Solve2(string seed, u64 start, int length)
{
    string result;
    for (int i = 0; i < length; ++i) {
        result.push_back(GetChar(seed, start - 1 + i));
    }
    return result;
}

int main()
{
    assert(Solve("abcde", 60, 8) == "dceacbed");
    cout << Solve("pwbtjcvn", 1344, 16) << endl;

    assert(Solve2("abcde", 60, 8) == "dceacbed");
    assert(Solve2("abcde", 100000000000060ull, 8) == "edebcaac");
    cout << Solve2("pwbtjcvn", 100000000001344ull, 16) << endl;
    return 0;
}
