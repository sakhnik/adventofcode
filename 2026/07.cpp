#include <cmath>
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>
#include <regex>
#include <string>
#include <cassert>

using namespace std;

constexpr double EPS = 1e-9;

// sum(coefficient * point) = (x, y)
struct Eq {
    map<string, double> c;
    double x = 0, y = 0;

    void Add(const string &name, double k)
    {
        if (fabs(c[name] += k) < EPS)
            c.erase(name);
    }

    void Subtract(const Eq &o, double k)
    {
        for (auto &[name, v] : o.c)
            Add(name, -k * v);
        x -= k * o.x;
        y -= k * o.y;
    }
};

struct Task
{
    map<string, Eq> rows;

    Task(istream &&is)
    {
        static const regex absolute(R"((\w+) is at (-?\d+),(-?\d+))");
        static const regex relative(R"((\w+) is ([+-]\d+),([+-]\d+) from (\w+))");
        static const regex between(R"((\w+) is between (\w+) and (\w+))");

        string line;
        smatch m;

        while (getline(is, line)) {
            Eq e;
            if (regex_match(line, m, absolute)) {
                e.Add(m[1], 1);
                e.x = stoi(m[2]);
                e.y = stoi(m[3]);
            } else if (regex_match(line, m, relative)) {
                e.Add(m[1], 1);
                e.Add(m[4], -1);
                e.x = stoi(m[2]);
                e.y = stoi(m[3]);
            } else if (regex_match(line, m, between)) {
                e.Add(m[1], 2);
                e.Add(m[2], -1);
                e.Add(m[3], -1);
            }
            Insert(std::move(e));
        }
    }

    // Gauss-Jordan elimination.
    void Insert(Eq &&e)
    {
        auto terms = e.c;
        for (auto &[name, v] : terms) {
            if (auto r = rows.find(name); r != rows.end() && e.c.count(name))
                e.Subtract(r->second, e.c.at(name));
        }

        auto [pivot, k] = *e.c.begin();
        for (auto &[name, v] : e.c) {
            v /= k;
        }
        e.x /= k;
        e.y /= k;

        for (auto &[name, row] : rows) {
            if (auto t = row.c.find(pivot); t != row.c.end())
                row.Subtract(e, t->second);
        }

        rows.emplace(pivot, e);
    }

    string Solve(const string &name) const
    {
        auto p = rows.at(name);
        return to_string(static_cast<int>(p.x)) + ',' + to_string(static_cast<int>(p.y));
    }
};

int main()
{
    Task test{istringstream{R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
)"}};
    assert(test.Solve("SHOVEL") == "10185,13797");

    Task task{ifstream{"07.txt"}};
    cout << task.Solve("SHOVEL") << endl;
    cout << task.Solve("X") << endl;

    return 0;
}
