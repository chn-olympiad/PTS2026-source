#include <bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define ll long long
#define il inline
#define pb push_back
const int N = 205, K = 3005, mod = 20000003, SZ = 5.2e7 + 5;
pair <ll, bool> mp[SZ]; ll num[SZ]; int cnt, head[mod], nxt[SZ];
ll q[SZ]; int hd, tl;
struct _ {int mat, add, cnt;} trans[N][2];
int ID, T, n, k, a[N], b[N], lst[N]; string s; 
bool ins(ll u, pair <ll, bool> v)
{
    int w = u % mod;
    for (int i = head[w]; i; i = nxt[i]) if (num[i] == u) return 0;
    cnt++; nxt[cnt] = head[w]; head[w] = cnt; num[cnt] = u; mp[cnt] = v; return 1;
}
pair <ll, bool> qry(ll u)
{
    int w = u % mod;
    for (int i = head[w]; i; i = nxt[i]) if (num[i] == u) return mp[i];
    return {0, 0};
}
void prt(ll u)
{
    if (!u) return;
    pair <ll, bool> sta = qry(u);
    prt(sta.fi); cout << sta.se;
}
int main()
{
    freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> ID >> T;
    while (T--)
    {
        for (int i = 0; i <= cnt; i++) mp[i] = {0, 0}, num[i] = 0;
        for (int i = 0; i < mod; i++) head[i] = nxt[i] = 0;
        cin >> n >> k >> s; s = " " + s;
        for (int i = 1; i <= n; i++) a[i] = s[i] - '0';
        for (int i = 0; i <= n; i++)
        {
            for (int j = 1; j <= i; j++)
            {
                if (j == 1 && i == n) {lst[i] += n - 1; continue;}
                bool ok = 0;
                for (int l = j; l <= i; l++) if (a[l] != a[l-j+1])
                {
                    if (!a[l]) lst[i] += i - j + 1;
                    else lst[i] += l - j; ok = 1;
                    break;
                }
                if (!ok) lst[i] += i - j + 1;
            }
        }
        for (int i = 0; i <= n; i++) for (int o : {0, 1})
        {
            if (i != n && o == a[i+1]) trans[i][o] = {i + 1, 0, 0};
            else
            {
                for (int j = 1; j <= i; j++) b[j] = a[j]; b[i+1] = o;
                int mat = 0, add = 0, cnt = 0;
                for (int len = 1; len <= i; len++)
                {
                    bool ok = 1;
                    for (int j = 1; j <= len; j++) if (a[j] != b[i+1-len+j]) ok = 0;
                    if (ok) mat = len;
                }
                for (int j = 1; j <= i + 1 - mat; j++)
                {
                    if (j == 1 && i == n) {cnt += n - 1; continue;}
                    bool ok = 0;
                    for (int l = j; l <= i + 1; l++) if (b[l] != a[l-j+1])
                    {
                        if (!b[l]) add++, cnt += i - j + 2;
                        else cnt += l - j; ok = 1;
                        break;
                    }
                    assert(ok);
                }
                trans[i][o] = {mat, add, cnt};
            }
        }
        hd = tl = 1; q[1] = 0; bool had = 0;
        while (hd <= tl)
        {
            ll u = q[hd++]; 
            bool can = u & 1; u >>= 1;
            int mat = u / K / K, add = u / K % K, cnt = u % K; u = u << 1 | can;
            if (can && cnt + lst[mat] == k) {prt(u); cout << "\n"; had = 1; break;}
            for (int o : {0, 1})
            {
                _ sta = trans[mat][o];
                int _mat = sta.mat, _add = add + sta.add, _cnt = cnt + add + sta.cnt;
                if (_cnt + lst[_mat] > k) continue;
                ll hsh = 1ll * _mat * K * K + _add * K + _cnt;
                hsh <<= 1; if (can | _mat == n) hsh++;
                if (ins(hsh, {u, o})) q[++tl] = hsh;
            }
        }
        if (!had) cout << "Impossible\n";
        for (int i = 0; i <= n; i++) a[i] = b[i] = lst[i] = 0;
    }
    return 0;
}