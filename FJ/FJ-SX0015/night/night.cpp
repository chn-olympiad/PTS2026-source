#include<bits/stdc++.h>
#define rep(i, s, t) for(int i = (s); i <= (t); i ++)
#define per(i, s, t) for(int i = (s); i >= (t); i --)
using namespace std;
template<typename T> void chmin(T& x, T y) { x = min(x, y); }
template<typename T> void chmax(T& x, T y) { x = max(x, y); }
typedef long long ll;

const int N = 255;
int c;

namespace SubB {
    bool f[N][N];
    tuple<int, int, int> g[N][N];
    int a[N], b[N], sa[N], n, m;
    void Main()
    {
        cin >> n >> m;
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, m) cin >> b[i];
        rep(i, 0, n + 1) sa[i] = 0;
        per(i, n, 1) sa[i] = a[i] ^ sa[i + 1];

        // rep(i, 1, n) if(278959470 == sa[i]) cerr << i << endl;
        // rep(i, 1, n) if((278959470 ^ 55589662) == sa[i]) cerr << i << endl;

        memset(f, 0, sizeof f);
        memset(g, 0, sizeof g);
        // cerr << n + 1 << " " << m + 1 << endl;
        f[n + 1][m + 1] = 1;
        per(i, n + 1, 3) per(j, m + 1, 3) if(f[i][j])
        {
            for(int d = i - 4; d >= 3; d -= 3)
                if((sa[d] ^ sa[i]) == b[j - 1])
                    f[d][j - 1] = f[i][j], g[d][j - 1] = {i, j, i - d};
            // cerr << i << " " << j << endl;
        }
        per(i, n + 1, 3) per(j, m + 1, 3) if(f[i][j])
        {
            if(a[i - 1] == b[j - 1])
                f[i - 1][j - 1] = f[i][j], g[i - 1][j - 1] = {i, j, 0};
        }
        if(f[3][3])
        {
            cout << "Yes\n";
            int cnt = 0;
            vector<int> ans;
            for(int i = 3, j = 3; i <= n; )
            {
                int ni, nj, c;
                tie(ni, nj, c) = g[i][j];
                if(c > 0)
                {
                    cnt ++;
                    int d = c / 3 - 1;
                    ans.push_back(2); ans.push_back(2); 
                    rep(j, 1, d) ans.push_back(1), ans.push_back(2), ans.push_back(2); 
                }
                i = ni, j = nj;
            }
            reverse(ans.begin(), ans.end());
            for(int i : ans) cout << i << " ";
            rep(i, 1, cnt) cout << 1 << " ";
            cout << "\n";
        }
        else
        {
            cout << "No\n";
        }
    }
}

namespace Sub1 {
    int a[N], b[N], a0[N], n, m;
    void Main()
    {
        cin >> n >> m;
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, m) cin >> b[i];
        rep(i, 0, (1 << n - m) - 1)
        {
            rep(j, 1, n) a0[j + n] = a[j];
            int l = n + 1, r = n + n;
            rep(j, 0, n - m - 1)
            {
                if(!((i >> j) & 1))
                    a0[++r] = a0[l] ^ a0[l + 1], l += 2;
                else a0[--l] = a0[r] ^ a0[r - 1], r -= 2;
            }
            bool ok = 1;
            rep(j, 1, m)
                ok &= a0[l + j - 1] == b[j];
            if(ok)
            {
                cout << "Yes\n";
                rep(j, 0, n - m - 1)
                    cout << 1 + ((i >> j) & 1) << " ";
                cout << "\n";
                return;
            }
        }
        cout << "No\n";
    }
}

namespace Sub2 {
    int a[N], b[N], a0[N], n, m;
    void Main()
    {
        cin >> n >> m;
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, m) cin >> b[i];
        int x = 0;
        rep(i, 1, n) x ^= a[i];
        if(x == b[1])
        {
            cout << "Yes\n";
            rep(i, 1, n - m) cout << 1 << " ";
            cout << "\n";
        }
        else cout << "No\n";
    }
}

void solve()
{
    if(c >= 1 && c <= 2) return Sub1::Main();
    if(c == 3) return Sub2::Main();
    if(c >= 7 && c <= 11) return SubB::Main();
}

signed main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);cin.tie(0);
    int t; cin >> c >> t;
    while(t --) solve();

    return 0;
}