// tang tang ti
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 30030;

struct Node { int x, pos; } s[N];

int qr[N], ql[N], a[N], top, vis[N], b[N];
// int A[N], usd[N];

void init(int c, int t) {
    return;
}

// int query(int l, int r) {
//     memset(usd, 0, sizeof(usd));
//     int now = 0;
//     for (int i = l; i <= r; i++) {
//         usd[A[i]] = 1;
//         while (usd[now] == 1) now++;
//     }
//     return now;
// }

int Query(int l, int r) {
    return query(l - 1, r - 1);
}

bool cmp(Node x, Node y) {
    return x.x < y.x;
}

std::vector<int> perm(int n) {
    int pos = 1;
    for (int i = n - 1; i >= 1; i--) {
        ql[i] = Query(1, i);
        // cout << "i = " << i << " ql = " << ql[i] << endl;
        if (ql[i] == 0) {
            pos = i + 1; break;
        }
    }
    for (int i = pos; i >= 2; i--) {
        qr[i] = Query(i, n);
        // cout << "i = " << i << " qr = " << qr[i] << endl;
    }
    ql[n] = qr[1] = n; a[pos] = 0;
    memset(vis, 0, sizeof(vis));
    vis[0] = 1; top = 0;
    for (int i = pos + 1; i <= n; i++) {
        if (ql[i] > ql[i - 1]) {
            a[i] = ql[i - 1];
            // cout << "a = " << a[i] << endl;
            s[++top] = {ql[i - 1], i};
            vis[ql[i - 1]] = 1;
        }
    }
    for (int i = pos - 1; i >= 1; i--) {
        if (qr[i] > qr[i + 1]) {
            a[i] = qr[i + 1];
            s[++top] = {qr[i + 1], i};
            vis[qr[i + 1]] = 1;
        }
    }
    sort(s + 1, s + top + 1, cmp);
    int cnt = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (vis[i] == 0) b[++cnt] = i;
    }
    int L = pos, R = pos;
    for (int i = 1; i <= top; i++) {
        if (s[i].pos < L) {
            for (int j = L - 1; j >= s[i].pos + 1; j--) {
                a[j] = b[cnt--];
            }
            L = s[i].pos;
        } else {
            for (int j = R + 1; j <= s[i].pos - 1; j++) {
                a[j] = b[cnt--];
            }
            R = s[i].pos;
        }
    }
    vector<int> ans;
    for (int i = 1; i <= n; i++)
        ans.push_back(a[i]);
    return ans;
}

// int main() {
//     int c, t; scanf("%d%d", &c, &t);
//     while (t--) {
//         int n; scanf("%d", &n);
//         for (int i = 0; i <= n - 1; i++)
//             scanf("%d", &A[i]);
//         vector<int> ans = perm(n);
//         bool flag = 0;
//         for (int i = 0; i <= n - 1; i++) {
            
//             for (int j = i; j <= n - 1; j++) {
//                 memset(usd, 0, sizeof(usd));
//                 int now = 0;
//                 for (int k = i; k <= j; k++) {
//                     usd[ans[k]] = 1;
//                     while (usd[now] == 1) now++;
                    
//                 }
//                 // if (now != query(i, j)) {
//                 //     cout << "l = " << i << " r = " << j << " " << now << " " << query(i, j) << endl;
//                 //     flag = 1; break;
//                 // }
//                 if (flag) break;
//             }
//             if (flag) break;
//         }
//         if (flag) cout << "WA" << endl;
//         else cout << "AC" << endl;
//         // for (auto x : ans)
//         //     cout << x << " ";
//         // cout << endl;
//     }
    
    
    
//     return 0;
// }