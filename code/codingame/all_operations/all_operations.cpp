#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

bool is_good(int x) {

    if (x < 8)
        return false;

    if ((x % 4) == 0)
        return true;

    constexpr int BOUND = 50000;
    for (int e = 1; e < BOUND; e++) {
        for (int v = 2 * e; v < BOUND; v += e){

            int c = v / e;
            if (c * (e + 1) * (e + 1) == x) {

                return true;
            }
        }
    }

    return false;
}


int main()
{
    int n;
    cin >> n; cin.ignore();

    vector<int> v(n);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x; cin.ignore();

        v[i] = x;
        // cerr << x << " ";
    }
    cerr << endl;

    for (int i = 0; i < n; i++) {

        cout << (is_good(v[i]) ? "YES" : "NO") << endl;
    }
}