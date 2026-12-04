#include <iostream>
#include <fstream>
#include <cassert>

using namespace std;

int Eval(const string &b)
{
    for (int i = 1; i < b.size(); ++i) {
        bool ok = true;
        for (int j = 0; j < i && ok; ++j) {
            char ref = '?';
            for (int k = j; k < b.size(); k += i) {
                if (b[k] == '?')
                    continue;
                if (ref == '?')
                    ref = b[k];
                else if (ref != b[k]) {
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
