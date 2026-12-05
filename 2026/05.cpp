#include <iostream>
#include <unordered_set>
#include <functional>
#include <vector>
#include <numeric>
#include <cassert>

using namespace std;

using ActionsT = vector<function<int(int)>>;

int Replace(int n, int from, int to)
{
    if (from == 0 && n == 0)
        return to;

    int res = 0;
    int mul = 1;

    while (n > 0) {
        int digit = n % 10;
        res += (digit == from ? to : digit) * mul;
        mul *= 10;
        n /= 10;
    }

    return res;
}

int ToOctal(int n)
{
    int res = 0;
    int mul = 1;

    do {
        res += (n % 8) * mul;
        n /= 8;
        mul *= 10;
    } while (n > 0);

    return res;
}

struct Displ
{
    ActionsT actions;
    std::unordered_set<int> nums;

    Displ(const ActionsT &actions)
        : actions{actions}
    {
    }

    Displ& Search(int left, int n)
    {
        nums.insert(n);

        if (left == 0)
            return *this;

        for (int i = 0; i < actions.size(); ++i) {
            auto m = actions[i](n);
            Search(left - 1, m);
        }
        return *this;
    }

    unordered_set<int> explored;

    Displ& Search2(int n)
    {
        if (!explored.insert(n).second)
            return *this;

        nums.insert(n);

        for (int i = 0; i < actions.size(); ++i) {
            auto m = actions[i](n);
            if (m <= 9999) {
                Search2(m);
            }
        }
        return *this;
    }

    int Eval() const
    {
        return accumulate(nums.begin(), nums.end(), 0);
    }
};

int main()
{
    // [9] [*9] [/2] [1->9] [oct] [bksp]
    ActionsT test = {
        [](int a) { return a * 10 + 9; },
        [](int a) { return a * 9; },
        [](int a) { return a / 2; },
        [](int a) { return Replace(a, 1, 9); },
        [](int a) { return ToOctal(a); },
        [](int a) { return a / 10; }
    };

    assert(Displ{test}.Search(3, 0).Eval() == 4268);

    //const char *const INPUT = "[0->3] [/2] [9] [bksp] [oct] [*5] [1->9] [4] [*7]";
    ActionsT task = {
        [](int a) { return Replace(a, 0, 3); },
        [](int a) { return a / 2; },
        [](int a) { return a * 10 + 9; },
        [](int a) { return a / 10; },
        [](int a) { return ToOctal(a); },
        [](int a) { return a * 5; },
        [](int a) { return Replace(a, 1, 9); },
        [](int a) { return a * 10 + 4; },
        [](int a) { return a * 7; },
    };
    cout << Displ{task}.Search(3, 0).Eval() << endl;

    assert(Displ{test}.Search2(0).Eval() == 35332647);
    cout << Displ{task}.Search2(3).Eval() << endl;
    return 0;
}
