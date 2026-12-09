#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

enum criterion {
    Mod4, Search
};

struct result {
    int x;
    int a, b, c, d, e;
};

bool check_result(const result& res) {
    const auto [ x, a, b, c, d, e ] = res;

    int v = a + e;
    if (!(b == v + e && c * e == v && d == v * e))
        return false;
    
    if (a + b + c + d != x)
        return false;

    return true;
}


void print_result(const result& res, criterion crit) {
    const auto [ x, a, b, c, d, e ] = res;
    cerr << "---------------------------------" << endl;
    cerr << ((crit == Mod4) ? "(case x%4)" : "(case search)") << endl;
    cerr << "x = " << x << endl;
    cerr << "Found: ";
    cerr << "a = " << a << ", ";
    cerr << "b = " << b << ", ";
    cerr << "c = " << c << ", ";
    cerr << "d = " << d << ", ";
    cerr << "e = " << e << "\n";
    cerr << "a + b + c + d = " << a + b + c + d << endl;
    cerr << "a + e = " << a + e << "\n";
    cerr << "b - e = " << b - e << "\n";
    cerr << "c * e = " << c * e << "\n";
    cerr << "d / e = " << d / e << "\n";
    
    if (check_result(res))
        cerr << "CORRECT" << endl;
    else
        cerr << "ERROR" << endl;

    cerr << "---------------------------------" << endl;
}


bool is_good(int x) {

    if (x < 8)
        return false;

    if ((x % 4) == 0) {

        /*
        int e = 1;
        int c = x / 4;
        int d = c;
        int a = c - 1;
        int b = c + 1;
        print_result({ x, a, b, c, d, e }, Mod4);
        */

        return true;
    }

    constexpr int BOUND = 50000;
    for (int e = 1; e < BOUND; e++) {
        for (int v = 2 * e; v < BOUND; v += e){

            int c = v / e;
            if (c * (e + 1) * (e + 1) == x) {

                /*
                int a = v - e;
                int b = v + e;
                int d = v * e;
                print_result({ x, a, b, c, d, e }, Search);
                */

                return true;
            }
        }
    }

    // cerr << "x = " << x << ", not good" << endl;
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