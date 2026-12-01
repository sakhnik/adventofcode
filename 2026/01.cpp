#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <cassert>

using namespace std;

const char *const TEST = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

pair<long long, long long> Solve(istream &&is)
{
    unordered_map<int, int> f;
    int a;
    while (is >> a) {
        f[a]++;
    }
    auto n = f.size();
    vector<pair<int, int>> v(f.begin(), f.end());
    sort(v.begin(), v.end(), [](auto &a, auto &b) { return a.second > b.second; });
    return {(long long) v[0].first * v[1].first * v[2].first, (long long) v[n - 1].first * v[n - 2].first * v[n - 3].first};
}

int main()
{
    auto [a, b] = Solve(istringstream{TEST});
    assert(a == 186276);
    assert(b == 193050);

    auto [c, d] = Solve(ifstream{"01.txt"});
    cout << c << '\n' << d << endl;

    return 0;
}
