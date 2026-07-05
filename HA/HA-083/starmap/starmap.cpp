#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;
const int N = 505, M = 205; 
int n, d[N]; 

void init(int c, int t) {
    return;
}
//g++ grader.cpp starmap.cpp -o i -std=gnu++14 -O2 -static

int id[N][N], tot, vs[M], cnt, g[N][N]; 
bitset <M> s[M], es, sid[M]; 

void solve (bitset <M> &P) {
    P = P^es; 
    bitset <M> ans; 
    for (int i = tot-1;i >= 0;i--) {
        if (P[i] == 0) continue; 
        P = P^s[i]; ans = ans^sid[i]; 
    }
    for (int i = 0;i < cnt;i++) {
        if (ans[i]) {
            int x = vs[i]; 
            vector <int> td; 
            for (int j = 0;j < n;j++) if (x>>j&1) td.push_back(j+1); 
            invert(td); 
        }
    }
}

void starmap(int _n, int m, int k, int p, vector<int> u, vector<int> v) {
    n = _n; 
    for (int i = 1;i <= n;i++) d[i] = 0; 
    memset(g, 0, sizeof g); 
    for (int i = 0;i < m;i++) d[u[i]] ^= 1, d[v[i]] ^= 1, g[u[i]][v[i]] = g[v[i]][u[i]] = 1; 
    if (n <= 18) {
        es = 0; cnt = 0; tot = 0; 
        for (int i = 1;i <= n;i++) {
            for (int j = i+1;j <= n;j++) id[i][j] = tot++, id[j][i] = id[i][j]; 
        }
        for (int j = 0;j < tot;j++) s[j] = sid[j] = 0; 
        for (int i = 0;i < m;i++) {
            if (u[i] > v[i]) swap(u[i], v[i]); 
            es[id[u[i]][v[i]]] = 1; 
        }
        for (int i = 0;i < (1<<n);i++) {
            if (__builtin_popcount(i) != k) continue;
            bitset <M> ts = 0, ids = 0;
            for (int j = 0;j < n;j++) {
                for (int z = j+1;z < n;z++) {
                    if ((i>>j&1) && (i>>z&1)) ts[id[j+1][z+1]] = 1;
                }
            }
            for (int j = tot-1;j >= 0;j--) {
                if (ts[j] == 0) continue; 
                if (s[j].any()) ts ^= s[j], ids ^= sid[j]; 
                else { 
                    s[j] = ts; vs[cnt] = i;  
                    ids[cnt] = 1; 
                    cnt++; 
                    sid[j] = ids; 
                    break; 
                }
            }
        }
    }
    if (k%2 == 0) {
        if (k%4 == 0) {
            if ((n*(n-1)/2)%2 == m%2) {
                report(n*(n-1)/2); 
                if (n <= 18) {
                    bitset <M> k; 
                    for (int i = 0;i < tot;i++) k[i] = 1; 
                    solve(k); 
                }
            }
            else {
                report(n*(n-1)/2-1);
                if (n <= 18) {
                    bitset <M> k; 
                    for (int i = 1;i < tot;i++) k[i] = 1; 
                    solve(k); 
                }
            }
        }
        else {
            report(n*(n-1)/2); 
            if (n <= 18) {
                bitset <M> k; 
                for (int i = 0;i < tot;i++) k[i] = 1; 
                solve(k); 
            }
        }
    }
    else {
        int sm = 0, o0 = 0, o1 = 0; 
        for (int i = 1;i <= n;i++) {
            while (d[i]+2 < n) d[i] += 2; 
            sm += d[i]; 
            if (d[i] == n-2) o1++; else o0++; 
        }
        sm /= 2;
        if (k%4 == 3) {
            report(sm);
            if (n <= 18) {
                bitset <M> k;
                for (int i = 0;i < tot;i++) k[i] = 1; 
                vector <int> ts;  
                for (int i = 1;i <= n;i++) {
                    if (d[i] == n-2) ts.push_back(i); 
                }
                for (int i = 0;i < ts.size();i += 2) {
                    k[id[ts[i]][ts[i+1]]] = 0; 
                }
                solve(k); 
            }
            else if (k == 3) {
                for (int i = 1;i <= n;i++) {
                    for (int j = 1;j <= n;j++) {
                        if (i == j) continue; 
                        g[i][j] ^= 1; 
                    }
                }
                vector <int> ts;  
                for (int i = 1;i <= n;i++) {
                    if (d[i] == n-2) ts.push_back(i); 
                }
                for (int i = 0;i < ts.size();i += 2) {
                    g[ts[i]][ts[i+1]] ^= 1, g[ts[i+1]][ts[i]] ^= 1; 
                }
                for (int i = 2;i <= n;i++) {
                    for (int j = i+1;j <= n;j++) {
                        if (g[i][j]) {
                            invert({1, i, j}); 
                        }
                    }
                }
            }
        }
        else {
            if (sm%2 == m%2) {
                report(sm); 
                if (n <= 18) {
                    bitset <M> k;
                    for (int i = 0;i < tot;i++) k[i] = 1; 
                    vector <int> ts;  
                    for (int i = 1;i <= n;i++) {
                        if (d[i] == n-2) ts.push_back(i); 
                    }
                    for (int i = 0;i < ts.size();i += 2) {
                        k[id[ts[i]][ts[i+1]]] = 0; 
                    }
                    solve(k); 
                }
            }
            else {
                if (o1) {
                    report(sm-1);
                    if (n <= 18) {
                        bitset <M> k;
                        for (int i = 0;i < tot;i++) k[i] = 1; 
                        vector <int> td;  
                        for (int i = 1;i <= n;i++) {
                            if (d[i] == n-2) td.push_back(i); 
                        }
                        for (int i = 0;i < td.size();i += 2) {
                            k[id[td[i]][td[i+1]]] = 0; 
                        }
                        if (td.size() >= 6) {
                            int x = td[2], y = td[4]; 
                            k[id[x][y]] = 1; k[id[td[0]][x]] = 1; k[id[td[0]][y]] = 1; 
                        }
                        else if (td.size() >= 4) {
                            for (int i = 1;i <= n;i++) if (d[i] == n-1) {
                                int x = i, y = td[2]; 
                                k[id[x][y]] = 1; k[id[td[0]][x]] = 1; k[id[td[0]][y]] = 1; 
                                break; 
                            }
                        }
                        else {
                            int x = 0, y = 0; 
                            for (int i = 1;i <= n;i++) {
                                if (d[i] == n-1) {
                                    if (x == 0) x = i; 
                                    else if (y == 0) {
                                        y = i; break; 
                                    }
                                }
                            } 
                            k[id[x][y]] = 1; k[id[td[0]][x]] = 1; k[id[td[0]][y]] = 1; 
                        }
                        solve(k); 
                    }
                } 
                else {
                    report(sm-3);
                    if (n <= 18) {
                        bitset <M> k; 
                        for (int i = 0;i < tot;i++) k[i] = 1; 
                        k[id[1][2]] = k[id[2][3]] = k[id[3][1]] = 0; 
                        solve(k); 
                    }
                } 
            } 
        }
    }
}
