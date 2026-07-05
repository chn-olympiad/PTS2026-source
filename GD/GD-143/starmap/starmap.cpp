#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;

const int N = 3e3 + 10;
int cc, T;

void init(int c, int t) { cc = c; T = t; }

struct Node { int d, idx; } b[N];
bool cmp(Node x, Node y) { return x.d < y.d; }
int f[N][N], a[N][N], d[N];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    memset(a, 0, sizeof a);
    memset(d, 0, sizeof d);
    for(int i = 0; i < m; i++) {
        int l = min(u[i], v[i]), r = max(u[i], v[i]);
        d[l]++; d[r]++;
        a[l][r] = a[r][l] = 1;
    }
    int res = m, ti = 0;
    for(int i = 1; i <= n; i++) b[i].d = d[i], b[i].idx = i;
    vector<int> s[N];
    for(ti = 1; ti <= p; ti++) {
        sort(b + 1, b + 1 + n, cmp);
        s[ti].resize(k);
        int sum = 0, cnt = 1; s[ti][0] = b[1].idx;
        for(int i = 2; i <= n; i++) { 
            int tem = 0, x = b[i].idx;
            for(int j = 1; j <= cnt; j++) {
                a[s[ti][j - 1]][x] ? tem-- : tem++;
                // cout << x << " " << s[ti][j - 1] << " " << a[s[ti][j - 1]][x] << "\n";
            }
            if(tem < 0) continue;
            s[ti][cnt++] = x; sum += tem;
            if(cnt == k) break;
        }
        if(sum <= 0 || cnt != k) break;
        // cout << "#" << sum << "\n";
        res += sum;
        // for(int i = 0; i < k; i++) cout << s[ti][i] << " ";
        // cout << "\n";
        for(int i = 0; i < k - 1; i++)
            for(int j = i + 1; j < k; j++) {
                int x = s[ti][i], y = s[ti][j];
                if(a[x][y]) { d[x]--; d[y]--; a[x][y] = a[y][x] = 0; }
                else { d[x]++; d[y]++; a[x][y] = a[y][x] = 1; }
                // cout << "#" << x << " " << y << " " << a[x][y] << "\n";
            }
        for(int i = 1; i <= n; i++) b[i].d = d[i], b[i].idx = i;
    }
    // cout << res << " " << ti << "\n";
    report(res);
    for(int i = 1; i < ti; i++) 
        invert(s[i]);
}

// int main() {
//     cin.tie(0) -> sync_with_stdio(0);

//     return 0;
// }