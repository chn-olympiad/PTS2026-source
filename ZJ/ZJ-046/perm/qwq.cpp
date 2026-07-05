#include <bits/stdc++.h>
#define REP(i, l, r) for (int i = (l); i <= (r); i ++)
#define DEP(i, r, l) for (int i = (r); i >= (l); i --)
#define CUP(i, l, r) for (int i = (l); i < (r); i ++)
#define fi first
#define se second
#define pb emplace_back
#define mems(a, v) memset((a), (v), sizeof(a))
#define memc(a, b) memset((a), (b), sizeof(b))
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) (int)((x).size())
using namespace std;

mt19937 rnd(time(0));

int main() {
    int n = 300;
    cout << "0 10\n";
    REP(t, 1, 10) {
        vector<int> p(n);
        CUP(i, 0, n) p[i] = i;
        shuffle(ALL(p), rnd);
        cout << n << '\n';
        CUP(i, 0, n) cout << p[i] << ' ';
        cout << '\n';
    }
}