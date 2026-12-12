#include <algorithm>
#include <cassert>
#include <climits>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;
using LL = long long;
const LL INF = LLONG_MAX / 4;

struct Task
{
    using MapT = vector<string>;
    unordered_map<char, MapT> recursive, mundane;
    int level;
    int n;

    using P = pair<LL, LL>;
    using V = vector<LL>;
    using M = vector<V>;

    struct Block {
        vector<P> doors;
        M dist;
    };
    map<pair<char, int>, Block> memo;

    struct Graph {
        // child doors in parent coords
        vector<P> nodes;
        vector<vector<P>> adj;
    };

    Task(istream &&is, int level)
        : level{level}
    {
        string line;
        char name = 0;
        int stage = 0;
        while (getline(is, line)) {
            if (line.empty()) {
                ++stage;
                continue;
            }
            if (line.starts_with("Room")) {
                name = line[6];
                stage = 0;
                continue;
            }
            if (stage == 1)
                recursive[name].push_back(line);
            else if (stage == 2)
                mundane[name].push_back(line);
        }
        n = recursive.begin()->second.size();
    }

    LL Pow(LL a, int k)
    {
        LL s = 1;
        for (int i = 0; i < k; ++i)
            s *= a;
        return s;
    }

    Block PruneDeadway(const Block &b)
    {
        V keep;
        for (size_t i = 0; i < b.doors.size(); ++i) {
            for (size_t j = 0; j < b.doors.size(); ++j) {
                if (i != j && b.dist[i][j] < INF) {
                    keep.push_back(i);
                    break;
                }
            }
        }

        Block r;
        for (int i : keep)
            r.doors.push_back(b.doors[i]);

        r.dist.assign(keep.size(), V(keep.size(), INF));
        for (size_t i = 0; i < keep.size(); ++i) {
            for (size_t j = 0; j < keep.size(); ++j) {
                r.dist[i][j] = b.dist[keep[i]][keep[j]];
            }
        }
        return r;
    }

    // BFS inside the room.
    Block Level0(char type)
    {
        const MapT &g = mundane.at(type);

        Block b;
        for (int i = 0; i < n; ++i) {
            if (g[0][i] == '.') b.doors.emplace_back(0, i);
            if (g[i][0] == '.') b.doors.emplace_back(i, 0);
            if (g[n - 1][i] == '.') b.doors.emplace_back(n - 1, i);
            if (g[i][n - 1] == '.') b.doors.emplace_back(i, n - 1);
        }

        int m = b.doors.size();
        b.dist.assign(m, V(m, INF));

        for (int i = 0; i < m; ++i) {
            M d(n, V(n, INF));
            queue<P> q;
            d[b.doors[i].first][b.doors[i].second] = 0;
            q.emplace(b.doors[i].first, b.doors[i].second);

            while (!q.empty()) {
                auto [r, c] = q.front();
                q.pop();

                constexpr const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
                for (int k = 0; k < 4; ++k) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < 0 || nc < 0 || nr >= n || nc >= n)
                        continue;
                    if (g[nr][nc] != '.' || d[nr][nc] != INF)
                        continue;

                    d[nr][nc] = d[r][c] + 1;
                    q.push({nr, nc});
                }
            }

            for (int j = 0; j < m; ++j) {
                b.dist[i][j] = d[b.doors[j].first][b.doors[j].second];
            }
        }

        return PruneDeadway(b);
    }

    // Graph of the n x n children of (type, k); children are level k-1, s x s cells each.
    Graph BuildGraph(char type, int k)
    {
        LL s = Pow(n, k);

        Graph g;
        map<P, int> pos;
        V base;
        vector<const Block *> blk;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                const Block &ch = Get(recursive.at(type)[i][j], k - 1);
                base.push_back(g.nodes.size());
                blk.push_back(&ch);
                for (auto [r, c] : ch.doors) {
                    pos[{i * s + r, j * s + c}] = g.nodes.size();
                    g.nodes.emplace_back(i * s + r, j * s + c);
                }
            }
        }

        g.adj.assign(g.nodes.size(), {});

        // edges inside each child
        for (int t = 0; t < n * n; ++t) {
            const Block &ch = *blk[t];
            for (size_t a = 0; a < ch.doors.size(); ++a) {
                for (size_t b = 0; b < ch.doors.size(); ++b) {
                    if (a != b && ch.dist[a][b] < INF)
                        g.adj[base[t] + a].emplace_back(base[t] + b, ch.dist[a][b]);
                }
            }
        }

        // links between neighbour children
        for (auto &[p, u] : pos) {
            auto [r, c] = p;
            if (c % s == s - 1 && pos.count({r, c + 1})) {
                int v = pos[{r, c + 1}];
                g.adj[u].emplace_back(v, 1);
                g.adj[v].emplace_back(u, 1);
            }
            if (r % s == s - 1 && pos.count({r + 1, c})) {
                int v = pos[{r + 1, c}];
                g.adj[u].emplace_back(v, 1);
                g.adj[v].emplace_back(u, 1);
            }
        }

        return g;
    }

    static V Dijkstra(const Graph &g, const V &sources)
    {
        V d(g.nodes.size(), INF);
        priority_queue<P, vector<P>, greater<>> pq;

        for (int s : sources) {
            d[s] = 0;
            pq.push({0, s});
        }

        while (!pq.empty()) {
            auto [dd, u] = pq.top();
            pq.pop();
            if (dd > d[u])
                continue;

            for (auto [v, w] : g.adj[u]) {
                if (dd + w < d[v]) {
                    d[v] = dd + w;
                    pq.emplace(d[v], v);
                }
            }
        }

        return d;
    }

    // Door-to-door matrix of a level-k block from its children's matrices.
    Block& Get(char type, int k)
    {
        auto key = make_pair(type, k);
        auto it = memo.find(key);
        if (it != memo.end())
            return it->second;

        if (k == 0) {
            return memo[key] = Level0(type);
        }

        Graph g = BuildGraph(type, k);
        LL S = Pow(n, k + 1);

        V bd;
        for (size_t u = 0; u < g.nodes.size(); ++u) {
            auto [r, c] = g.nodes[u];
            if (r == 0 || c == 0 || r == S - 1 || c == S - 1)
                bd.push_back(u);
        }

        Block b;
        for (int u : bd)
            b.doors.push_back(g.nodes[u]);

        b.dist.assign(bd.size(), V(bd.size(), INF));
        for (size_t i = 0; i < bd.size(); ++i) {
            auto d = Dijkstra(g, {bd[i]});
            for (size_t j = 0; j < bd.size(); ++j)
                b.dist[i][j] = d[bd[j]];
        }

        return memo[key] = PruneDeadway(b);
    }

    LL Solve()
    {
        int k = level + 1;
        Graph g = BuildGraph('T', k);

        LL S = Pow(n, k + 1);

        V src, dst;
        for (size_t u = 0; u < g.nodes.size(); ++u) {
            if (g.nodes[u].second == 0)
                src.push_back(u);
            if (g.nodes[u].second == S - 1)
                dst.push_back(u);
        }

        auto d = Dijkstra(g, src);

        LL best = INF;
        for (int u : dst)
            best = min(best, d[u]);
        return best;
    }
};

const char *const TEST = R"(
Room "T":

92tt9
2929t
TTt2T
ttt29
99t9t

##.##
##..#
..#..
#...#
##.##


Room "t":

t9tt9
9t2tt
t9t9t
tt22t
9tt29

##.##
##..#
..#..
#..##
##.##


Room "9":

92229
ttt9t
t2ttt
t9t29
9tt9t

##.##
###.#
..#..
#.###
##.##


Room "2":

92299
222t2
222t2
9t222
29229

##.##
#..##
..#..
##..#
##.##
)";

int main()
{
    assert(Task{istringstream{TEST}, 0}.Solve() == 40);
    assert(Task{istringstream{TEST}, 8}.Solve() == 19472200);

    cout << Task{ifstream{"12.txt"}, 8}.Solve() << endl;
    return 0;
}
