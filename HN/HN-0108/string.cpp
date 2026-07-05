#include <algorithm>
#include <iostream>
#include <cstring>
#include <climits>
#include <stdio.h>
#include <vector>
#include <cmath>
#include <queue>
#define ll long long
#define pb push_back
#define endl '\n'

using namespace std;
const int N = 59, K = 2009, M = 16;
int c, T, n, k, dp[N][N][K];
struct dnode {int a[K]; int len;} st, d;
struct node {int stx, sty, stk, type;} from[N][N][K];
vector <int> rans;

inline ll cost(dnode x) {
    int ans = 0;
    for (int i = 1; i <= x.len; i ++)
        for (int j = i; j <= x.len; j ++) {
            int flag = 0;
            for (int l = i; l <= j; l ++) {
                if (x.a[l] > st.a[l - i + 1]) {
                    flag = 1;
                    break;
                }else if (x.a[l] < st.a[l - i + 1]) {
                    flag = -1;
                    break;
                }
            }
            if (flag == 0) {
                if (j - i + 1 >= n)
                    flag = 1;
                else flag = -1;
            }
            if (flag == -1) ans ++;
        }
    return ans;
}
inline int ct(dnode x) {
    for (int i = 1; i <= x.len; i ++) {
        int flag = 1, j = i + n - 1;
        if (j > x.len) return 0;
        for (int p = i; p <= j; p ++) {
            if (st.a[p - i + 1] != x.a[p]) {
                flag = 0;
                break;
            }
        }
        if (flag) return 1;
    }
    return 0;
}

inline int check(dnode x) {
    if (!ct(x)) return 0;
    if (cost(x) != k) return 0;
    return 1;
}

inline void getmn(int x, int y, int z, int xx, int yy, int zz, int type) {
    if (dp[x][y][z] > dp[xx][yy][zz] + 1) {
        dp[x][y][z] = dp[xx][yy][zz] + 1;
        from[x][y][z] = {xx, yy, zz, type};
        return void();
    }
}
inline void solve() {
    if (c <= 3) {
        cin >> n >> k;
        for (int i = 1; i <= n; i ++) {
            char s;
            cin >> s;
            st.a[i] = s - '0';
        }
        st.len = n;
        int flag = 0;
        for (int l = n; l <= 15; l ++) {
            for (int i = 0; i < (1 << l); i ++) {
                d.len = l;
                for (int j = 1; j <= l; j ++)
                    d.a[j] = ((i >> j - 1) & 1);
                if (check(d)) {
                    flag = 1;
                    for (int j = 1; j <= l; j ++)
                        cout << d.a[j];
                    cout << endl;
                    break;
                }
            }
            if (flag) break;
        }
        if (flag == 0)
            cout << "Impossible" << endl;
        return void();
    }
    string src;
    cin >> n >> k >> src;

    if (n * (n + 1) / 2 - 1 > k)
        return cout << "Impossible" << endl, void();
    memset(dp, 0x3f, sizeof(dp));
    dp[n - 1][n - 1][n * (n + 1) / 2 - 1] = n;
    for (int i = n * (n + 1) / 2 - 1; i < k; i ++) {
        for (int x = n - 1; x > 0; x --)
            for (int y = n - 1; y > 0; y --) {
                getmn(1, y, i, x, y, i, 1);
                getmn(x, 1, i, x, y, i, 2);
                if (i + x <= k) getmn(min(x + 1, n - 1), y, i + x, x, y, i, 3);
                if (i + y <= k) getmn(x, min(y + 1, n - 1), i + y, x, y, i, 4);
            }
    }
    int ansx = 0, ansy, nowk = k, mx = k * 2;
    for (int i = 1; i < n; i ++)
        for (int j = 1; j < n; j ++) {
            if (dp[i][j][k] < mx) {
                ansx = i;
                ansy = j;
                mx = dp[i][j][k];
            } 
        }
    // cerr << ansx << ' ' << ansy << ' ' << dp[ansx][ansy][nowk] << endl;
    node tmp;
    while (ansx != n - 1 || ansy != n - 1 || nowk != (n + 1) * n / 2 - 1) {
        rans.pb(from[ansx][ansy][nowk].type);
        tmp = from[ansx][ansy][nowk];
        ansx = tmp.stx; ansy = tmp.sty;
        nowk = tmp.stk;
    }
    reverse(rans.begin(), rans.end());

    int nowlen = n;
    for (auto i: rans) {
        if (i == 1) {
            for (int j = nowlen + 1; j > 1; j --)
                st.a[j] = st.a[j - 1];
            st.a[1] = 1;
        }else if (i == 2){
            st.a[nowlen + 1] = 1;
        }else if (i == 3) {
            for (int j = nowlen + 1; j > 1; j --)
                st.a[j] = st.a[j - 1];
            st.a[1] = 0;
        }
        nowlen ++;
    }
    for (int i = 1; i <= nowlen; i ++)
        cout << st.a[i];
    cout << endl;
    memset(st.a, 0, sizeof(st.a));

    rans.clear();

    return void();
}

int main() {

    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    cin >> c >> T;
    while (T --) {
        solve();
    }

    return 0;
}