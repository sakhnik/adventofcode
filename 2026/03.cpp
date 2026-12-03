#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cassert>

using namespace std;

int Solve(const vector<string> &m)
{
    int H = m.size();
    int W = m[0].size();

    int ans = 0;

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (m[r][c] != '#')
                continue;
            for (int i = 1; i + c < W && i + r < H; ++i) {
                if (m[r][c + i] == '#' && m[r + i][c + i] == '#' && m[r + i][c] == '#')
                    ++ans;
            }
        }
    }

    return ans;

}

int Solve2(const vector<string> &m)
{
    int H = m.size();
    int W = m[0].size();

    int ans = 0;

    auto isOutside = [&](int r, int c) {
        return r < 0 || c < 0 || r >= H || c >= W;
    };

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (m[r][c] != '#')
                continue;
            for (int i = 0; i + c < W && i + r < H; ++i) {
                for (int j = 1; ; ++j) {
                    int r1 = r + i, c1 = c + j;
                    if (isOutside(r1, c1))
                        break;
                    int r2 = r1 - j, c2 = c1 + i;
                    if (isOutside(r2, c2))
                        break;
                    int r3 = r2 - i, c3 = c2 - j;
                    if (isOutside(r3, c3))
                        break;
                    if (m[r1][c1] == '#' && m[r2][c2] == '#' && m[r3][c3] == '#') {
                        ++ans;
                    }
                }
            }
        }
    }

    return ans;
}

vector<string> Parse(istream &&is)
{
    vector<string> m;
    string l;
    while (getline(is, l))
        m.push_back(l);
    return m;
}

int main()
{
    assert(Solve({"#.#.#", ".....", "#.#.#", ".....", "#.#.#"}) == 5);
    cout << Solve(Parse(ifstream{"03.txt"})) << endl;

    assert(Solve2({"..#..", ".....", "#...#", ".....", "..#.."}) == 1);
    assert(Solve2({"#.###", ".##.#", "##.##", ".#.#.", ".##.#"}) == 5);
    cout << Solve2(Parse(ifstream{"03.txt"})) << endl;
    return 0;
}
