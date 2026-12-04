#include <iostream>
#include <fstream>
#include <cassert>

using namespace std;

int Eval(const string &b)
{
    for (int i = 1; i < b.size(); ++i) {
        bool ok = true;
        for (int j = 0; j < b.size() && ok; ++j) {
            char ch2 = b[j];
            for (int k = j + i; k < b.size(); k += i) {
                char ch1 = b[k];
                if (ch1 != ch2 && ch1 != '?' && ch2 != '?') {
                    ok = false;
                    break;
                }
            }
        }
        if (ok)
            return i;
    }

    return b.size();
}

int main()
{
    assert(Eval("rgbrgbrgbr") == 3);
    assert(Eval("?rv") == 2);
    assert(Eval("o??v???y") == 5);
    assert(Eval("??bg?v??") == 4);
    assert(Eval("??b?????") == 1);
    assert(Eval("???") == 1);

    std::ifstream ifs{"04.txt"};
    int res = 0;
    string l, s;
    while (getline(ifs, l)) {
        res += Eval(l);
        s += l;
    }
    cout << res << endl;
    cout << Eval(s) << endl;
    return 0;
}
