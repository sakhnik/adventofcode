#include <iostream>
#include <fstream>
#include <unordered_map>
#include <cassert>

using namespace std;

const char *const PUZZLE = "byoobryorrbbvorbrvryvrvyvbbobbbbvborybyryyovborrbbrvvrrrrbboryroooyyrborbybbbrvvyobvybrbrrrorrybrvbrrroobbbobrbyovyvvrvybybbyyrrrbbvybbbrrrvobovbbrbvyryyybyobyrvybbrvbrbbbryorybrobrvboyyyoovbboryvbvrbbvborrboovobrorrrvyoryyvbvrbyyvryrorvbbbrvbrbyoorrvoobvryyvryyyyvooryrbbbbbobbyyvvrrryyobbbbbryyrbybrrrorrobyrvyyyoovybobbbbbroobyoyrrobryboyrbroyyvyyorobbyrrobrrbrrrorvovryvoorvvvyrbbbybbvrvvbbrbyroybyvvrrbbvrvbbvrrvorrryrbbrvboybrybobbyorbvbrbrrbbyorryyyrobobryoyvbboobbvboorvryooybvvobbrrybryyroyrrbryoroybrrybrvooybobbyrrrobrbvroryrroyrooobovrybbrobyrobrroryyrryoybrrryovvryrrbovbbovbbybyrvvorovboroyryvbvvvyobbrbbvyoovbvvvborybrbyyroobyvoovvoyyyvrovrororvovbbyrbybbbbyobborvvbyooryrvbrvroovrrbvvyyvyovryvyvbybvrrrbyrobrvvoboryybrrbrborvvvyyyrorbyrrrobyvbrrbbyroobrybrybyobyovyrobyrrbybrbrbvvbrbrbyrrvrbyvvvvrobbbybyrobryobovryyrybbvoryyrooybrvoyrrvoybybrvbbbrbrbrrrbrrbbrbybbrvvvybyvroyyrryybrrrryorbobbrrrvbrbbbbboyrrvobyyyobvvoovyobrooyrvbyvor";

string pat = "roygbv";
string patpat = pat + pat;

int Solve(const string &prog)
{
    int res = 0;
    int pos = 0;

    for (int pc = 0; pc < prog.size(); ++pc) {
        auto i = patpat.find(prog[pc], pos % pat.size() + 1);
        auto dist = i - pos;
        res += dist;
        pos = i % pat.size();
    }
    return res;
}

int Solve2(const string &prog)
{
    int res = 0;
    int pos = 0;

    unordered_map<char, int> counts;
    for (char cmd : prog) {
        counts[cmd]++;
    }

    for (int pc = 0; pc < prog.size(); ++pc) {
        auto cur = pat[pos % pat.size()];
        for (int j = patpat.find_last_of(cur); j > 0; --j) {
            char cmd = patpat[j];
            if (counts[cmd]) {
                --counts[cmd];

                // one simulated jump + (count - 1) * 6 in the optimal program
                auto i = patpat.find(cmd, pos % pat.size() + 1);
                auto dist = i - pos;
                res += dist + counts[cmd] * pat.size();
                pos = (i + counts[cmd] * pat.size()) % pat.size();
                pc += counts[cmd];
                counts.erase(cmd);
                break;
            }
        }
    }

    return res;
}

int main()
{
    fstream ifs{"02.txt"};
    assert(Solve("obbvb") == 16);
    assert(Solve("roygbv") == 11);
    assert(Solve("vbgyor") == 30);
    assert(Solve("vvvvvv") == 35);
    cout << Solve(PUZZLE) << endl;

    assert(Solve2("rybryb") == 32);
    assert(Solve2("vrvbvg") == 33);
    assert(Solve2("groovyyoyo") == 55);
    assert(Solve2("roygbvroygbvroygbv") == 103);
    cout << Solve2(PUZZLE) << endl;
    return 0;
}
