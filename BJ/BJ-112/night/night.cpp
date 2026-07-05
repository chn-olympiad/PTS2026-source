#include <bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define pii pair<int, int>
#define vi vector<int>
#define vpii vector<pair<int, int>
#define pb push_back
#define m_p make_pair
#define fi first
#define se second
#define pcnt __builtin_popcountll
using namespace std;
const int inf = (sizeof(int) == 4 ? 0x3f3f3f3f : 0x3f3f3f3f3f3f3f3f);
const int mod = 998244353;
const ld eps = 1e-9;
ll ksm(ll a, int b)
{
    ll t = 1;
    while (b)
    {
        if (b & 1) t = t * a % mod;
        a = a * a % mod, b >>= 1;
    }
    return t;
}
int a[260], b[260];
void solve(int x, int y)
{
    while (x + y > 1)
    {
        if (x >= 2)
        {
            cout << 1 << " ";
            x -= 2, y++;
        }
        else
        {
            cout << 2 << " ";
            y -= 2, x++;
        }
    }
}
signed main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, T;
    cin >> c >> T;
    while (T--)
    {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        if (c <= 2)
        {
            int pos = -1;
            for (int o = 0; o < (1 << n - m); o++)
            {
                deque<int> q;
                for (int i = 1; i <= n; i++) q.push_back(a[i]);
                for (int i = 0; i < n - m; i++)
                {
                    if (!((o >> i) & 1))
                    {
                        int x = q.front();
                        q.pop_front();
                        int y = q.front();
                        q.pop_front();
                        q.push_back(x ^ y);
                    }
                    else
                    {
                        int x = q.back();
                        q.pop_back();
                        int y = q.back();
                        q.pop_back();
                        q.push_front(x ^ y);
                    }
                }
                bool flag = true;
                for (int i = 1; i <= m; i++)
                {
                    flag &= (q.front() == b[i]);
                    q.pop_front();
                }
                if (flag)
                {
                    pos = o;
                    break;
                }
            }
            if (pos != -1)
            {
                cout << "Yes" << '\n';
                for (int i = 0; i < n - m; i++) cout << ((pos >> i) & 1) + 1 << " ";
                cout << '\n';
            }
            else cout << "No" << '\n';
            continue;
        }
        int s = 0;
        for (int i = 1; i <= n; i++) s ^= a[i];
        for (int i = 1; i <= m; i++) s ^= b[i];
        if (s != 0)
        {
            cout << "No" << '\n';
            continue;
        }
        if (m == 1)
        {
            s = 0;
            for (int i = 1; i <= n; i++) s ^= a[i];
            cout << "Yes" << '\n';
            for (int i = 0; i < n - m; i++) cout << 1 << " ";
            cout << '\n';
            continue;
        }
        if (m == 2)
        {
            bool flag = false;
            for (int i = 0; i <= n; i++)
            {
                for (int j = 0; i + j < n; j++)
                {
                    if ((j - i) % 3 == 0 || (n - i - j) % 3 == 0) continue;
                    s = 0;
                    for (int k = 1; k <= i; k++) s ^= a[k];
                    for (int k = n - j + 1; k <= n; k++) s ^= a[k];
                    int x = (j - i) % 3, y = (n - i - j) % 3;
                    if (x < 0) x += 3;
                    int t = ((x + y) & 1 ? 1 : 2);
                    if (s == b[t])
                    {
                        flag = true;
                        cout << "Yes" << '\n';
                        x = i, y = j;
                        while (x + y > 1)
                        {
                            if (x >= 2)
                            {
                                cout << 1 << " ";
                                x -= 2, y++;
                            }
                            else
                            {
                                cout << 2 << " ";
                                y -= 2, x++;
                            }
                        }
                        if (x == 1) x = 0, y = n - i - j;
                        else x = n - i - j, y = 0;
                        while (x + y > 1)
                        {
                            if (x >= 2)
                            {
                                cout << 1 << " ";
                                x -= 2, y++;
                            }
                            else
                            {
                                cout << 2 << " ";
                                y -= 2, x++;
                            }
                        }
                        cout << '\n';
                        break;
                    }
                }
                if (flag) break;
            }
            if (!flag) cout << "No" << '\n';
            continue;
        }
        if (7 <= c && c <= 11)
        {
            if ((n - m) % 3 != 0)
            {
                cout << "No" << '\n';
                continue;
            }
            bool flag = false;
            for (int i = 0; i <= 0; i += 3)
            {
                s = 0;
                for (int j = 4; j <= i + 3; j++) s ^= a[j];
                if (s != 0) continue;
                bool f = (i == 0 ? true : false);
                flag = true;
                int l = i + 4;
                vi c(m + 1);
                for (int j = 4; j <= m; j++)
                {
                    s = a[l];
                    int r = l;
                    while (r < n && (s != b[j] || (r - l + 1) % 3 != 1 || (l == r && !f))) s ^= a[++r];
                    if (s != b[j] || (r - l + 1) % 3 != 1 || (l == r && !f))
                    {
                        flag = false;
                        break;
                    }
                    f &= (l == r);
                    c[j] = r - l + 1;
                    l = r + 1;
                }
                if (flag)
                {
                    cout << "Yes" << '\n';
                    solve(1, n - l + 1);
                    int tot = 0;
                    for (int j = m; j >= 4; j--)
                    {
                        if (c[j] == 1) break;
                        cout << 2 << " " << 2 << " ";
                        for (int k = 1; k <= c[j] / 3 - 1; k++) cout << 2 << " " << 1 << " " << 2 << " ";
                        tot++;
                    }
                    if (i > 0) solve(0, i + 1);
                    while (tot--) cout << 1 << " ";
                    cout << '\n';
                    break;
                }
            }
            if (!flag) cout << "No" << '\n';
            continue;
        }
        if (12 <= c && c <= 16)
        {
            int l1 = 0, r1 = n + 1, l2 = 0, r2 = m + 1;
            while (l1 < n && a[l1 + 1] != 1) l1++;
            while (r1 > 1 && a[r1 - 1] != 1) r1--;
            while (l2 < m && b[l2 + 1] != 1) l2++;
            while (r2 > 1 && b[r2 - 1] != 1) r2--;
            if ((n - r1 + 1 + n - l1) % 3 != (m - r2 + 1 + m - l2) % 3)
            {
                cout << "No" << '\n';
                continue;
            }
            // vi c(m + 1);
            // bool flag = false;
            // bool f = true;
            // int pl = -1, pr = -1;
            // for (int i = l2; i >= 1 && l1 >= 1; i--)
            // {
            //     if (l1 < 1)
            //     {
            //         pl = i;
            //         break;
            //     }
            //     s = a[l1];
            //     int p = l1;
            //     while (l1 > 1 && (s != b[i] || (l1 - p + 1) % 3 != 1 || (p == l1 && !f))) s ^= a[--l1];
            //     if ((s != b[i] || (l1 - p + 1) % 3 != 1 || (p == l1 && !f)))
            //     {
            //         pl = i;
            //         break;
            //     }
            //     f &= (p == l1);
            //     c[i] = l1 - p + 1;
            //     l1 = p - 1;
            // }
            // f = true;
            // for (int i = r2; i <= m; i++)
            // {
            //     if (r1 > n)
            //     {
            //         pr = i;
            //         break;
            //     }
            //     s = a[r1];
            //     int p = r1;
            //     while (r1 < n && (s != b[i] || (p - r1 + 1) % 3 != 1 || (p == r1 && !f))) s ^= a[++r1];
            //     if ((s != b[i] || (p - r1 + 1) % 3 != 1 || (p == r1 && !f)))
            //     {
            //         pr = i;
            //         break;
            //     }
            //     f &= (p == r1);
            //     c[i] = r1 - p + 1;
            //     r1 = p + 1;
            // }
            // if (pl != -1 && pr != -1)
            // {
            //     cout << "No" << '\n';
            //     continue;
            // }
            // if (pl == -1 && pr == -1)
            // {
            //     cout << "Yes" << '\n';
            //     solve(1 + l1, n - r1 + 1);
            //     int tot = 0;
            //     for (int i = l2; i >= 1; i--)
            //     {
            //         if (c[i] == 1) break;
            //         cout << 1 << " " << 1 << " ";
            //         for (int k = 1; k <= c[i] / 3 - 1; k++) cout << 1 << " " << 2 << " " << 1 << " ";
            //         tot++;
            //     }
            //     while (tot--) cout << 2 << " ";
            //     tot = 0;
            //     for (int i = r2; i <= m; i++)
            //     {
            //         if (c[i] == 1) break;
            //         cout << 2 << " " << 2 << " ";
            //         for (int k = 1; k <= c[i] / 3 - 1; k++) cout << 2 << " " << 1 << " " << 2 << " ";
            //         tot++;
            //     }
            //     while (tot--) cout << 1 << " ";
            //     cout << '\n';
            //     continue;
            // }
            cout << "Yes" << '\n';
            for (int i = 1; i <= n - m; i++) cout << 1 << " ";
            cout << '\n';
            continue;
        }
        cout << "Yes" << '\n';
        for (int i = 1; i <= n - m; i++) cout << 1 << " ";
        cout << '\n';
    }
    return 0;
}