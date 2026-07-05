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

int main() {
    REP(i, 1, 8) {
        char ch = i + '0';
        system(((string)"./t < starmap" + ch + ".in > starmap.out").c_str());
        if (system(((string)"diff starmap.out starmap" + ch + ".ans").c_str()))
            cout << "WA on " << ch << '\n';
    }
	return 0;
}