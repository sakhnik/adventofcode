#include <iostream>
#include <fstream>
#include <unordered_map>
#include <cassert>

using namespace std;

const char *const PUZZLE = "byoobryorrbbvorbrvryvrvyvbbobbbbvborybyryyovborrbbrvvrrrrbboryroooyyrborbybbbrvvyobvybrbrrrorrybrvbrrroobbbobrbyovyvvrvybybbyyrrrbbvybbbrrrvobovbbrbvyryyybyobyrvybbrvbrbbbryorybrobrvboyyyoovbboryvbvrbbvborrboovobrorrrvyoryyvbvrbyyvryrorvbbbrvbrbyoorrvoobvryyvryyyyvooryrbbbbbobbyyvvrrryyobbbbbryyrbybrrrorrobyrvyyyoovybobbbbbroobyoyrrobryboyrbroyyvyyorobbyrrobrrbrrrorvovryvoorvvvyrbbbybbvrvvbbrbyroybyvvrrbbvrvbbvrrvorrryrbbrvboybrybobbyorbvbrbrrbbyorryyyrobobryoyvbboobbvboorvryooybvvobbrrybryyroyrrbryoroybrrybrvooybobbyrrrobrbvroryrroyrooobovrybbrobyrobrroryyrryoybrrryovvryrrbovbbovbbybyrvvorovboroyryvbvvvyobbrbbvyoovbvvvborybrbyyroobyvoovvoyyyvrovrororvovbbyrbybbbbyobborvvbyooryrvbrvroovrrbvvyyvyovryvyvbybvrrrbyrobrvvoboryybrrbrborvvvyyyrorbyrrrobyvbrrbbyroobrybrybyobyovyrobyrrbybrbrbvvbrbrbyrrvrbyvvvvrobbbybyrobryobovryyrybbvoryyrooybrvoyrrvoybybrvbbbrbrbrrrbrrbbrbybbrvvvybyvroyyrryybrrrryorbobbrrrvbrbbbbboyrrvobyyyobvvoovyobrooyrvbyvor";

string pat = "roygbv";

int Solve(string p)
{
    int pos = 0;
    for (char ch : p) {
        do {
            pos++;
        } while (pat[pos % 6] != ch);
    }
    return pos;
}

int Solve2(string p)
{
    int pos = 0;
    unordered_map<char, int> f;
    for (char ch : p) {
        f[ch]++;
    }
    for (char ch : "rvbgyo") {
        if (f[ch] > 0) {
            do {
                pos++;
            } while (pat[pos % 6] != ch);
            pos += 6 * (f[ch] - 1);
        }
    }
    return pos;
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
