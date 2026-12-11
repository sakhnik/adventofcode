#include <algorithm>
#include <climits>
#include <iostream>
#include <regex>
#include <string>
#include <vector>
#include <sstream>
#include <cassert>
#include <fstream>

using namespace std;
using LL = long long;

struct Task
{
    struct Instr
    {
        bool add;
        LL arg;
        char cond;
        LL limit;
    };

    struct Range { LL lo, hi; };
    using Set = vector<Range>;

    vector<Instr> prog;

    Task(istream &&is)
    {
        static const regex add(R"(acc = acc \+ (-?\d+)(?: if acc ([<>]) (-?\d+))?)");
        static const regex sub(R"(acc = (-?\d+) - acc(?: if acc ([<>]) (-?\d+))?)");

        string line;
        smatch m;

        while (getline(is, line)) {
            if (line.empty())
                continue;

            bool isAdd = regex_match(line, m, add);
            bool isSub = !isAdd && regex_match(line, m, sub);
            assert(isAdd != isSub);

            Instr in{isAdd, stoll(m[1]), 0, 0};
            if (m[2].matched) {
                in.cond = m[2].str()[0];
                in.limit = stoll(m[3]);
            }
            prog.push_back(in);
        }
    }

    LL Solve(LL acc = 2026)
    {
        for (const auto &in : prog) {
            if (in.cond == '>' && acc <= in.limit || in.cond == '<' && acc >= in.limit)
                continue;
            acc = in.add ? acc + in.arg : in.arg - acc;
        }
        return acc;
    }

    LL Solve2()
    {
        Set s{{2026, 2026}};
        for (auto it = prog.rbegin(); it != prog.rend(); ++it) {
            s = Reverse(*it, s);
        }

        LL count = 0;
        for (Range r : s) {
            count += r.hi - r.lo + 1;
        }
        return count;
    }

    static void AddIntersection(Set &out, Range r, LL lo, LL hi)
    {
        r.lo = max(r.lo, lo);
        r.hi = min(r.hi, hi);
        if (r.lo <= r.hi)
            out.push_back(r);
    }

    Set& Merge(Set &s)
    {
        sort(s.begin(), s.end(), [](const auto &a, const auto &b) { return a.lo < b.lo; });

        size_t w = 1;
        for (int i = 1; i < s.size(); ++i) {
            if (s[i].lo <= s[w - 1].hi + 1)
                s[w - 1].hi = max(s[w - 1].hi, s[i].hi);
            else
                s[w++] = s[i];
        }
        s.resize(w);
        return s;
    }

    Set Reverse(const Instr &in, const Set &after)
    {
        Range yes{LLONG_MIN, LLONG_MAX}, no{LLONG_MAX, LLONG_MIN};
        if (in.cond == '>') {
            yes = {in.limit + 1, LLONG_MAX};
            no = {LLONG_MIN, in.limit};
        } else if (in.cond == '<') {
            yes = {LLONG_MIN, in.limit - 1};
            no = {in.limit, LLONG_MAX};
        }

        Set before;
        for (Range r : after) {
            Range inv = in.add ? Range{r.lo - in.arg, r.hi - in.arg}
                               : Range{in.arg - r.hi, in.arg - r.lo};
            AddIntersection(before, inv, yes.lo, yes.hi);   // instruction executed
            AddIntersection(before, r, no.lo, no.hi);       // instruction skipped
        }
        return Merge(before);
    }
};

int main()
{
    Task test{istringstream{R"(
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
)"}};

    assert(test.Solve() == 3545);
    assert(test.Solve2() == 40);

    Task task{ifstream{"11.txt"}};
    cout << task.Solve() << endl;
    cout << task.Solve2() << endl;

    return 0;
}
