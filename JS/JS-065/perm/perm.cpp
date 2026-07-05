#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef pair<int, int> PII;
const int N = 105;
int a[N], q[N][N], C, T;
map<int, PII> mp;
void init(int c, int t) {
    C = c;
    return ;
}
void solve_B(int n) {
    for (int len = 1; len <= n; len ++ )
        for (int l = 1; l <= n; l ++ ) {
            int r = l + len - 1; if (r > n) break;
            int res = query(l - 1, r - 1);
            if (mp[res] == make_pair(0, 0)) mp[res] = make_pair(l, r);
        }
    // for (int i = 1; i <= n; i ++ ) cout << mp[i].first << ' ' << mp[i].second << '\n';
    int l = mp[1].first, r = mp[1].second; a[l] = 0; queue<int> Q;
    for (int i = 2; i <= n; i ++ ) {
        int L = mp[i].first, R = mp[i].second;
        if (L == 0 && R == 0) {
            Q.push(i - 1);
        } else {
            if (L != l) a[L] = i - 1, l = L;
            else a[R] = i - 1, r = R;
            int now = l;
            while (Q.size()) {
                while (now < r && a[now] != -1) now ++ ;
                a[now] = Q.front(); Q.pop();
            }
        }
    }
}
void solve_A(int n) {
    map<int, int> mp;
        a[1] = 0;
        int now = 1, l = 2;
        for (int i = 2; i <= n; i ++ ) {
            q[1][i] = query(0, i - 1);
            if (q[1][i] > now) {
                a[i] = now, mp[now] = 1;
                for (int j = 0; j < q[1][i] - now - 1; j ++ ) a[l + j] = now + j + 1, mp[now + j + 1] = 1;
                l = i + 1, now = q[1][i] + 1;
            }
        }
        now = n - 1;
        for (int i = 1; i <= n; i ++ )
            if (a[i] == -1) {
                while (mp[now]) now -- ;
                a[i] = now; mp[now] = 1;
            }
}
std::vector<int> perm(int n) {
    for (int i = 0; i <= n; i ++ ) a[i] = -1;
    for (int i = 0; i <= n; i ++ ) 
        for (int j = 0; j <= n; j ++ ) q[i][j] = -1;
    if (C == 9 || C == 10) solve_A(n);
    else solve_B(n);
    vector<int> ans;
    for (int i = 1; i <= n; i ++ ) ans.push_back(a[i]);
    return ans;
}
/*
0 1
6
4 2 3 5 0 1
*/