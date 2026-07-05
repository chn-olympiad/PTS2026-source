#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int Do[505][505], meow[505][505];
int enc[71][71], cnt, x[71], y[71];
__int128 bases[129], fr[129], frr[129];
void add(__int128 u, __int128 tim) {
    __int128 frrr = 0;
    for(int i = cnt - 1; i >= 0; --i) {
        if(u & (__int128(1) << i)) {
            if(!fr[i]) {
                fr[i] = tim;
                bases[i] = u;
                frr[i] = frrr ^ (__int128(1) << i);
                return;
            }
            u ^= bases[i];
            frrr ^= frr[i];
        }
    }
}
int ovo[129];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    memset(meow, 0, sizeof meow);
    memset(enc, 0, sizeof enc);
    memset(x, 0, sizeof x);
    memset(y, 0, sizeof y);
    memset(bases, 0, sizeof bases);
    memset(fr, 0, sizeof fr);
    memset(frr, 0, sizeof frr);
    memset(ovo, 0, sizeof ovo);
    cnt = 0;
    for(int i = 0; i <= m - 1; ++i) {
        meow[u[i]][v[i]] = 1;
    }
    if(k == 3) {
        int ans = m;
        for(int i = 1; i <= n - 1; ++i) {
            for(int j = i + 1; j <= n - 1; ++j) {
                if(!meow[i][j]) {
                    Do[i][j] = 1;
                    meow[i][j] = 1;
                    ++ans;
                    ans -= meow[i][n]; ans -= meow[j][n];
                    meow[i][n] ^= 1;
                    meow[j][n] ^= 1;
                    ans += meow[i][n]; ans += meow[j][n];
                }
            }
        }
        int qwq = 0;
        for(int i = 1; i <= n - 1; ++i) {
            if(!meow[i][n]) {
                if(qwq) {
                    Do[qwq][i] ^= 1;
                    qwq = 0;
                    ++ans;
                }
                else {
                    qwq = i;
                }
            }
        }
        report(ans);
        for(int i = 1; i <= n - 1; ++i) {
            for(int j = i + 1; j <= n - 1; ++j) {
                if(Do[i][j]) {
                    Do[i][j] = 0;
                    invert(vector <int> ({i, j, n}));
                }
            }
        }
    }
    else if(k % 4 == 3) {
        int ans = m;
        for(int i = 2; i <= n; ++i) {
            for(int j = i + 1; j <= n; ++j) {
                if(!meow[i][j]) {
                    Do[i][j] = 1;
                    meow[i][j] = 1;
                    ++ans;
                    ans -= meow[1][i]; ans -= meow[1][j];
                    meow[1][i] ^= 1;
                    meow[1][j] ^= 1;
                    ans += meow[1][i]; ans += meow[1][j];
                }
            }
        }
        int qwq = 0;
        for(int i = 2; i <= n; ++i) {
            if(!meow[1][i]) {
                if(qwq) {
                    Do[qwq][i] ^= 1;
                    qwq = 0;
                    ++ans;
                }
                else {
                    qwq = i;
                }
            }
        }
        report(ans);
    }
    else if(k % 4 == 2) {
        report(n * (n - 1) / 2);
    }
    else if(k % 4 == 0) {
        report(n * (n - 1) / 2 - ((n * (n - 1) / 2 - m) % 2));
    }
    else {
        int ans = m, ops = 0;
        for(int i = 1; i <= n - 1; ++i) {
            for(int j = i + 1; j <= n - 1; ++j) {
                if(!meow[i][j]) {
                    Do[i][j] = 1;
                    meow[i][j] = 1;
                    ++ans;
                    ans -= meow[i][n]; ans -= meow[j][n];
                    meow[i][n] ^= 1;
                    meow[j][n] ^= 1;
                    ans += meow[i][n]; ans += meow[j][n];
                    ++ops;
                }
            }
        }
        int qwq = 0;
        for(int i = 1; i <= n - 1; ++i) {
            if(!meow[i][n]) {
                if(qwq) {
                    Do[qwq][i] ^= 1;
                    qwq = 0;
                    ++ans;
                    ++ops;
                }
                else {
                    qwq = i;
                }
            }
        }
        report(ans - (ops % 2) * (2 * (ans == n * (n - 1) / 2) + 1));
    }
}