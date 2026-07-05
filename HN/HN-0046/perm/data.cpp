#include<bits/stdc++.h>
using namespace std;
const int maxn = 30005;
int n = 3;
int p[maxn];
mt19937 rnd(time(0));
int main() {
    freopen("perm.in", "w", stdout);
    int sid = 0, T = 6; cout << sid << ' ' << T << endl;
    // cout << n << endl;
    // int x = n / 2;
    // for (int i = 0; i < n; i++)
    //     if (i < x) cout << (x - i) * 2 - 1 << ' ';
    //     else cout << (i - x) * 2 << ' ';
    // cout << endl;
    // return 0;
    for (int i = 0; i < n; i++) p[i] = i;
    do {
        cout << n << endl;
        for (int i = 0; i < n; i++) cout << p[i] << ' ';
        cout << endl;
    } while (next_permutation(p, p + n));
    return 0;
}