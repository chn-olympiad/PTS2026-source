#include "starmap.h"
#include <vector>
#include <iostream>

using namespace std;

const int N = 505, M = N * (N - 1) / 2;

int _C, _T;
int n, m, k, p, a[N][N], s[100000], used[100000], ans[100000], num;

void init(int c, int t) {
    _C = c;
    _T = t;
}

void clear() {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            a[i][j] = 0;
        }
    }
}

int getval(int s) {
    int sum = 0;

    for(int i = 0; i < n; i++) {
        if(((s >> i) & 1) == 0) {
            continue;
        }

        for(int j = 0; j < n; j++) {
            if(((s >> j) & 1) == 0) {
                continue;
            }

            sum += a[i][j];
        }
    }

    return k * (k - 1) / 2 - sum;
}

void change(int s) {
    for(int i = 0; i < n; i++) {
        if(((s >> i) & 1) == 0) {
            continue;
        }

        for(int j = 0; j < n; j++) {
            if(((s >> j) & 1) == 0 || i == j) {
                continue;
            }
            
            a[i][j] ^= 1;
        }
    }
}

void starmap(int N, int M, int K, int P, vector<int> u, vector<int> v) {
    n = N;
    m = M;
    k = K;
    p = P;

    clear();
    
    for(int i = 0; i < m; i++) {
        a[u[i] - 1][v[i] - 1] = a[v[i] - 1][u[i] - 1] = 1;
    }

    // if(n <= 18) {
        int cnt = 0, cur = m;

        for(int i = 0; i < (1 << n); i++) {
            if(__builtin_popcount(i) == k) {
                s[++cnt] = i;
            }
        }
        for(int i = 1; i <= cnt; i++) {
            used[i] = 0;
        }

        num = m;

        while(p) {
            int mx = -1;

            for(int i = 1; i <= cnt; i++) {
                if(used[i] && getval(s[i]) > 0) {
                    mx = i;
                }
            }
            if(mx == -1) {
                mx = 1;
                for(int i = 2; i <= cnt; i++) {
                    if(getval(s[i]) > getval(s[mx])) {
                        mx = i;
                    }
                }
            }

            if(getval(s[mx]) <= 0) {
                break;
            }
            
            if(used[mx]) {
                used[mx] = 0;
                cur += getval(s[mx]);
                change(s[mx]);
                p++;
            } else {
                used[mx] = 1;
                cur += getval(s[mx]);
                change(s[mx]);
                p--;
            }
        }
        
        vector<int> ive;

        report(cur);
        ive.resize(k);
        for(int i = 1; i <= cnt; i++) {
            if(used[i]) {
                for(int j = 0, p = 0; j < n; j++) {
                    if((s[i] >> j) & 1) {
                        ive[p++] = j + 1;
                    }
                }

                invert(ive);
            }
        }
    // }
}