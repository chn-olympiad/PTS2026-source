#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il int rd(){
    int s = 0, w = 1;
    char ch = getchar();
    for (; ch < '0' || ch > '9'; ch = getchar()) if (ch == '-') w = -1;
    for (; ch >= '0' && ch <= '9'; ch = getchar()) s = ((s << 1) + (s << 3) + ch - 48);
    return s * w;
}
const int N = 4005, INF = 1e9;
int cid, T, n, k, a[N], b[N], f[N], pf[N];
char s[N];
il bool ck(int m){
    bool ans = 0;
    for (int i = 1; i + n - 1 <= m; i++){
        bool flg = 1;
        for (int j = 1; j <= n; j++) flg &= (a[j] == b[i + j - 1]);
        ans |= flg;
    }
    if (!ans) return 0;
    int cnt = 0;
    for (int l = 1; l <= m; l++) for (int r = l; r <= m; r++){
        bool flg = 0, tag = 0;
        int lk = min(r - l + 1, n);
        for (int j = 1; j <= lk; j++) if (a[j] != b[l + j- 1]) {flg = b[l + j - 1] < a[j], tag = 1; break;}
        if (!tag) flg = r - l + 1 < n;
        if (flg) cnt++;
    } return cnt == k;
}
signed Main(){
    n = rd(), k = rd(), scanf ("%s", s + 1);
    for (int i = 1; i <= n; i++) a[i] = s[i] - 48;
    if (cid <= 3){
        for (int L = n; L <= 15; L++){
            for (int S = 0; S < (1 << L); S++){
                for (int i = 1; i <= L; i++) b[i] = ((S >> (i - 1)) & 1);
                if (ck(L)){
                    for (int i = 1; i <= L; i++) printf ("%d", b[i]);
                    return puts(""), 0;
                }
            }
        } return puts("Impossible"), 0;
    } else if (cid <= 6){
        int L = 0, ansp = 0;
        if (k < n * (n + 1) / 2 - 1) return puts("Impossible"), 0;
        f[0] = -1;
        for (int i = 1; i <= k; i++){
            f[i] = INF;
            for (int j = 1; j * (j + 1) / 2 <= i && j < n; j++){
                int w = f[i - j * (j + 1) / 2] + j + 1;
                if (f[i] > w) f[i] = w, pf[i] = j;
            }
        }
        for (int i = 1; i <= n; i++) b[++L] = 0; k -= (n * (n + 1) / 2 - 1);
        for (int i = 1; k - i * (n - 1) >= 0; i++) if (f[k - i * (n - 1)] < f[k - ansp * (n - 1)]) ansp = i;
        for (int i = 1; i <= ansp; i++) b[++L] = 0, k -= (n - 1);
        while (k){
            b[++L] = 1;
            for (int i = 1; i <= pf[k]; i++) b[++L] = 0;
            k -= pf[k] * (pf[k] + 1) / 2;
        }
        for (int i = 1; i <= L; i++) printf ("%d", b[i]);
        return puts(""), 0;
    } else if (cid <= 9){
        int L = n - 1, K = N - 5;
        if (k < n * (n - 1) / 2) return puts("Impossible"), 0;
        for (int i = 1; i <= K; i++) for (int j = 1; j <= i; j++){
            int x = j, s = j, y = f[i - s];
            while (x - y <= n && x - y > 1 && y && i >= s + x - 1 && x) x--, s += x, y = f[i - s];
            if (x - y > n || x - y == 1 || !y){ f[i] = j, pf[i] = x; break; }
        }
        for (int t = 1; ; t++) if (t * (t + 1) / 2 >= k){
            int x = t * (t + 1) / 2 - k;
            while (x){
                int l = pf[x], r = f[x], s = (r - l + 1) * (l + r) / 2;
                for (int t = L - n + 2; t <= L; t++) b[t] = 1;
                for (int t = l; t <= r; t++) b[++L] = 1;
                for (int t = 1; t < l - f[x - s]; t++) b[++L] = 0;
                x -= s;
            }
            for (int i = 1; i <= t - L; i++) printf ("%d", 0);
            for (int i = 1; i <= L; i++) printf ("%d", b[i]);
            return puts(""), 0;
        }
    }
    return 0;
}
signed main(){
    freopen ("string.in", "r", stdin);
    freopen ("string.out", "w", stdout);
    for (cid = rd(), T = rd(); T--;) Main();
    return 0;
}
/*
g++ string.cpp -o string -O2 -std=c++14
*/