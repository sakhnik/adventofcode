#include <climits>
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <algorithm>
#include <array>
#include <utility>
#include <cassert>
#include <format>

using namespace std;

using P = pair<int, int>;

struct Grid
{
    unordered_map<int, vector<int>> g;

    Grid(istream &&is)
    {
        string line;
        while (getline(is, line)) {
            auto i = line.find_first_of('-');
            int from = stoi(line.substr(0, i));
            istringstream iss{line.substr(i + 1)};
            string s;
            while (getline(iss, s, ',')) {
                auto to = stoi(s);
                g[from].push_back(to);
                g[to].push_back(from);
            }
        }

    }

    void Dump() const
    {
        for (auto &[from, adj] : g) {
            cout << from << '-';
            for (auto to : adj) {
                cout << to << ',';
            }
            cout << '\n';
        }
    }

    unordered_map<int, int> Bfs(int start)
    {
        queue<int> q;
        q.push(start);
        unordered_map<int, int> dist;
        dist[start] = 0;

        while (!q.empty()) {
            auto v = q.front();
            q.pop();
            for (auto u : g[v]) {
                if (dist.contains(u))
                    continue;
                dist[u] = dist[v] + 1;
                q.push(u);
            }
        }
        return dist;
    }

    int Solve()
    {
        int center = -1;
        int minDist = g.size();

        for (auto &[start, _] : g) {
            auto dist = Bfs(start);
            auto maxDist = max_element(dist.begin(), dist.end(), [](auto &a, auto &b) { return a.second < b.second; })->second;
            if (maxDist < minDist) {
                minDist = maxDist;
                center = start;
            }
        }

        return center;
    }

    unordered_map<int, P> AssignCoord()
    {
        unordered_map<int, P> coord;
        vector<int> corners;
        for (auto &[v, nb] : g) {
            if (nb.size() == 2) {
                corners.push_back(v);
            }
        }

        int c = corners[0];
        auto d1 = Bfs(c);
        int far = *max_element(corners.begin(), corners.end(), [&](int a, int b) { return d1[a] < d1[b]; });
        int p = -1;
        for (int v : corners) {
            if (v != c && v != far) {
                p = v;
            }
        }

        int L = d1[p];
        auto d2 = Bfs(p);
        for (auto &[v, _] : g) {
            int r = (d1[v] - d2[v] + L) / 2;
            coord[v] = {r, d1[v] - r};
        }
        return coord;
    }

    struct Transform
    {
        int a, b, c, d, tx, ty;   // [a b; c d] * p + (tx, ty)

        P operator()(P p) const
        {
            return {a * p.first + b * p.second + tx, c * p.first + d * p.second + ty};
        }
    };

    string Solve2(array<int, 3> ids, array<P, 3> fix, int target)
    {
        auto coord = AssignCoord();

        auto test = [&](Transform t) {
            P p = t(coord[ids[0]]);
            t.tx += fix[0].first - p.first;
            t.ty += fix[0].second - p.second;

            if (t(coord[ids[1]]) != fix[1] || t(coord[ids[2]]) != fix[2])
                return string{};

            auto r = t(coord[target]);
            return to_string(r.first) + ',' + to_string(r.second);
        };

        if (auto s = test({ 1,  0,  0,  1}); !s.empty()) return s;
        if (auto s = test({ 1,  0,  0, -1}); !s.empty()) return s;
        if (auto s = test({-1,  0,  0,  1}); !s.empty()) return s;
        if (auto s = test({-1,  0,  0, -1}); !s.empty()) return s;
        if (auto s = test({ 0,  1,  1,  0}); !s.empty()) return s;
        if (auto s = test({ 0,  1, -1,  0}); !s.empty()) return s;
        if (auto s = test({ 0, -1,  1,  0}); !s.empty()) return s;
        if (auto s = test({ 0, -1, -1,  0}); !s.empty()) return s;

        return "";
    }
};

int main()
{
    Grid test{std::istringstream{"7-8\n6-9,8\n1-4,6\n5-7,6,2\n9-2,4\n3-1\n8-3"}};
    assert(test.Solve() == 6);
    assert(test.Solve2({1, 2, 3}, {P{11, 20}, {10, 22}, {12, 20}}, 7) == "12,22");

    Grid task{std::ifstream{"06.txt"}};
    cout << task.Solve() << endl;
    cout << task.Solve2({1, 2, 3}, {P{47, 30}, {29, 59}, {56, 35}}, 2026) << endl;
    return 0;
}
