#include <algorithm>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
#include <map>
#include <sstream>

using namespace std;

struct P {
    int r, c;

    bool operator<(const P &b) const { return tie(r, c) < tie(b.r, b.c); }
    bool operator==(const P &b) { return r == b.r && c == b.c; }
};

using LL = int64_t;
using V = vector<int64_t>;
using M = vector<V>;

static constexpr LL INF = numeric_limits<LL>::max();

LL Solve(const vector<string> &m)
{
    int H = m.size();
    int W = m[0].size();

    vector<P> robots, shelters;
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (m[r][c] == '@')
                robots.push_back({r, c});
            if (m[r][c] == 'S')
                shelters.push_back({r, c});
        }
    }

    assert(robots.size() == shelters.size());
    int n = robots.size();

    M cost(n, V(n, INF));
    constexpr int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

    for (int i = 0; i < n; ++i) {
        vector<int> dist(H * W, -1);
        auto distAt = [&](int r, int c) -> int& { return dist[r * W + c]; };

        queue<P> q;
        q.push(robots[i]);
        distAt(robots[i].r, robots[i].c) = 0;

        while (!q.empty()) {
            P p = q.front();
            q.pop();
            for (int d = 0; d < 4; ++d) {
                int r = p.r + dr[d], c = p.c + dc[d];
                if (r < 0 || r >= H || c < 0 || c >= W)
                    continue;
                if (m[r][c] == '#' || distAt(r, c) >= 0)
                    continue;
                distAt(r, c) = distAt(p.r, p.c) + 1;
                q.push({r, c});
            }
        }

        for (int j = 0; j < n; ++j) {
            int d = distAt(shelters[j].r, shelters[j].c);
            if (d >= 0)
                cost[i][j] = d;
        }
    }

    vector<bool> used(cost.size(), false);
    unordered_map<vector<bool>, LL> memo;

    auto search = [&](int i, auto &&search) -> LL {
        if (i == cost.size())
            return 0;

        auto it = memo.find(used);
        if (it != memo.end())
            return it->second;

        auto best = INF;
        for (size_t j = 0; j < used.size(); ++j) {
            if (used[j] || cost[i][j] == INF)
                continue;
            used[j] = true;
            auto rest = search(i + 1, search);
            if (rest != INF)
                best = min(best, cost[i][j] + rest);
            used[j] = false;
        }

        return memo[used] = best;
    };

    return search(0, search);
}

LL Solve2(const vector<string> &m)
{
    int H = m.size();
    int W = m[0].size();
    constexpr const P dirs[] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

    // BFS from all shelters: distance to the nearest one
    M dist(H, V(W, -1));
    queue<P> q;
    using StateT = vector<P>;
    StateT start;
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (m[r][c] == '@')
                start.push_back({r, c});
            if (m[r][c] == 'S') {
                dist[r][c] = 0;
                q.push({r, c});
            }
        }
    }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (auto [dr, dc] : dirs) {
            int r2 = r + dr, c2 = c + dc;
            if (m[r2][c2] != '#' && dist[r2][c2] < 0) {
                dist[r2][c2] = dist[r][c] + 1;
                q.push({r2, c2});
            }
        }
    }

    auto estimate = [&](const StateT &s) {
        LL todo = 0;
        for (auto [r, c] : s)
            todo = max(todo, dist[r][c]);
        return todo;
    };

    // A* search: the smallest (steps done + estimate) is first
    using Item = tuple<int, int, StateT>; // total, steps, state
    priority_queue<Item, vector<Item>, greater<Item>> todo;
    map<StateT, int> best{{start, 0}};
    todo.push({estimate(start), 0, start});

    while (!todo.empty()) {
        auto [score, steps, cur] = todo.top();
        todo.pop();
        if (steps > best[cur])
            continue;

        for (auto [dr, dc] : dirs) {
            StateT s = cur;
            auto move = [&](P &p) {
                P to{p.r + dr, p.c + dc};
                if (m[to.r][to.c] != '#' && find(s.begin(), s.end(), to) == s.end())
                    p = to;
            };

            // front robots move first, so that others can follow them
            if (dr < 0 || dc < 0)
                for_each(s.begin(), s.end(), move);
            else
                for_each(s.rbegin(), s.rend(), move);
            sort(s.begin(), s.end());

            int newScore = estimate(s);
            if (newScore == 0)
                return steps + 1;

            if (!best.contains(s) || steps + 1 < best[s]) {
                best[s] = steps + 1;
                todo.push({steps + 1 + newScore, steps + 1, s});
            }
        }
    }

    return INF;
}

pair<LL, LL> Task1(istream &&is)
{
    pair<LL, LL> res = {1, 1};
    vector<string> m;
    string l;

    auto solve = [&] {
        if (!m.empty()) {
            res.first *= Solve(m);
            res.second *= Solve2(m);
        }
        m.clear();
    };

    while (getline(is, l)) {
        if (l.empty())
            solve();
        else
            m.push_back(l);
    }
    solve();

    return res;
}

const char *const TEST = R"(
###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################

#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################

#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################
)";

int main()
{
    assert(Task1(istringstream{TEST}) == make_pair<LL, LL>(48384, 21 * 16 * 34));

    auto res = Task1(ifstream{"10.txt"});
    cout << res.first << endl;
    cout << res.second << endl;

    return 0;
}
