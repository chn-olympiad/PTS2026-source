#include <bits/stdc++.h>
using namespace std;
int main() {
    ifstream inf("starmap.in");
    ifstream ouf("starmap.out");
    ifstream ans("starmap.ans");
    int c, T;
    inf >> c >> T;
    bool all_ok = true;
    for(int t = 1; t <= T; t++) {
        int a, b, c, d;
        ouf >> a >> b, ans >> c >> d;
        if(a != c) {
            cerr << "wa, wrong answer in #" << t << ".\n", exit(1);
        }
        if(!b) all_ok = false;
    }
    if(!all_ok) {
        cerr << "pa, points 0.25.\n", exit(0);
    }
    else {
        cerr << "ok, accepted.\n", exit(0);
    }
    return 0;
}