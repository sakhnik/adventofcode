#include <iostream>
#include <vector>
#include <bitset>
#include <algorithm>
#include <fstream>
#include <optional>
#include <cstdint>
#include <sstream>
#include <cassert>

using namespace std;

struct Task
{
    int H = 0, W = 0, cells = 0; 
    vector<string> grid;

    Task(istream &&is)
    {
        string l;
        while (getline(is, l)) {
            cells += count_if(l.begin(), l.end(), [](char c) { return c != '#'; });
            grid.push_back(l);
        }
        H = grid.size();
        W = grid[0].size();
    }

    enum Dir { U = 1, D = 2, L = 4, R = 8 };
    static constexpr int DR[] = { -1, 1, 0, 0 };
    static constexpr int DC[] = { 0, 0, -1, 1 };
    static constexpr int BIT[] = { U, D, L, R };
    static constexpr int OPP[] = { D, U, R, L };

    static constexpr string NAMES = "|-F7LJ";
    static constexpr int CONN[] = { U | D, L | R, D | R, D | L, U | R, U | L };
    static constexpr int COST[] = { 2, 3, 5, 7, 11, 13 };

    using CandsT = bitset<NAMES.size()>;
    using GridT = vector<vector<CandsT>>;

    GridT Init()
    {
        GridT cand(H, vector<CandsT>(W));
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                size_t s = NAMES.find(grid[r][c]);
                if (grid[r][c] == '.')
                    cand[r][c] = CandsT{}.set();
                else if (s != NAMES.npos)
                    cand[r][c] = CandsT{}.set(s);
            }
        }
        return cand;
    }

    CandsT At(const GridT &cand, int r, int c) const
    {
        return r >= 0 && r < H && c >= 0 && c < W ? cand[r][c] : CandsT{};
    }

    // Is s good in (r, c)?
    bool Ok(const GridT &cand, int s, int r, int c) const
    {
        for (int d = 0; d < 4; ++d) {
            CandsT nb = At(cand, r + DR[d], c + DC[d]);
            bool any = false, all = true;
            for (int t = 0; t < NAMES.size(); ++t) {
                if (nb.test(t)) {
                    bool back = CONN[t] & OPP[d];
                    any |= back;
                    all &= back;
                }
            }
            if (CONN[s] & BIT[d]) {
                if (!any)
                    return false;
            } else if (nb.any() && all) {
                return false;
            }
        }
        return true;
    }

    // false when dead end
    bool Deduce(GridT &cand) const
    {
        for (bool changed = true; changed;) {
            changed = false;
            for (int r = 0; r < H; ++r) {
                for (int c = 0; c < W; ++c) {
                    CandsT &m = cand[r][c];
                    if (m.none())
                        continue;   // obstruction
                    for (int s = 0; s < NAMES.size(); ++s) {
                        if (m.test(s) && !Ok(cand, s, r, c)) {
                            m.reset(s);
                            changed = true;
                            if (m.none())
                                return false;
                        }
                    }
                }
            }
        }
        return true;
    }

    bool NoTooShortLoop(const GridT &cand) const
    {
        vector<vector<bool>> seen(H, vector<bool>(W, false));
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (cand[r][c].count() != 1 || seen[r][c])
                    continue;
                seen[r][c] = true;
                int rn = r, cn = c, steps = 0;
                int out = CONN[cand[rn][cn]._Find_first()];
                for (;;) {
                    int d = 0;
                    while (!(out & BIT[d]))
                        ++d;
                    rn += DR[d];
                    cn += DC[d];
                    ++steps;
                    if (rn == r && cn == c) {
                        if (steps < cells)
                            return false;
                        break;
                    }
                    CandsT nb = At(cand, rn, cn);
                    if (nb.count() != 1 || seen[rn][cn])
                        break;   // open path
                    seen[rn][cn] = true;
                    out = CONN[nb._Find_first()] ^ OPP[d];
                }
            }
        }
        return true;
    }

    uint64_t Score(const GridT &cand) const
    {
        uint64_t s = 0;
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (cand[r][c].count() == 1)
                    s += (uint64_t)COST[cand[r][c]._Find_first()] * (1 + r + 1000ull * c);
            }
        }
        return s;
    }

    optional<uint64_t> Search(GridT cand) const
    {
        if (!Deduce(cand) || !NoTooShortLoop(cand))
            return {};

        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                if (cand[r][c].count() < 2)
                    continue;
                for (int s = 0; s < NAMES.size(); ++s) {
                    if (!cand[r][c].test(s))
                        continue;
                    GridT next = cand;
                    next[r][c] = CandsT{}.set(s);
                    if (auto res = Search(std::move(next)))
                        return res;
                }
                return {};
            }
        }

        return Score(cand);
    }

    uint64_t Solve()
    {
        GridT cand = Init();
        Deduce(cand);
        return Score(cand);
    }

    uint64_t Solve2()
    {
        return Search(Init()).value_or(-1);
    }
};

int main()
{
    Task test{istringstream{"...#..\n......\nF...F.\nL..7..\n......\n...#.."}};
    assert(test.Solve() == 290521);
    assert(test.Solve2() == 662985);

    Task test2{istringstream{R"(..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........)"}};
    assert(test2.Solve() == 1853455);
    assert(test2.Solve2() == 2663193);

    Task task{ifstream{"09.txt"}};
    cout << task.Solve() << endl;
    cout << task.Solve2() << endl;
    return 0;
}
