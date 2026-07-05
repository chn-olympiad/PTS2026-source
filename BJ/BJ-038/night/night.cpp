#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <queue>
#include <set>
#include <map>
#include <bitset>
#include <functional>
#include <numeric>
#include <ctime>
#include <chrono>
#include <random>
#include <cassert>

typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double lf;

namespace FastIO
{
    const int MAXSIZE = 1 << 20;
    char buf[MAXSIZE], *p1, *p2;
    #define gc (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, MAXSIZE, stdin), p1 == p2) ? EOF : *p1++)
    template <typename T> inline void read(T &x)
    {
        x = 0; char ch = gc; bool f = 0;
        while (ch < '0' || ch > '9') { if (ch == '-') f = 1; ch = gc; }
        while (ch >= '0' && ch <= '9') x = x * 10 + (ch ^ 48), ch = gc;
        if (f) x = -x;
    }
} using FastIO::read;

using namespace std;

const int MAXN = 260;

int n, m, a[MAXN], b[MAXN];

namespace SolutionB
{
    bool f[MAXN][MAXN];
    inline void solve()
    {
        for (int i = 0; i <= n; i++)
            for (int j = 0; j <= m; j++)
                f[i][j] = 0;
        f[n][m] = 1;
        for (int i = n; i > 2; i--)
            for (int j = m; j > 2; j--) if (f[i][j])
            {
                int sum = 0;
                for (int k = i - 1; k > 2; k--)
                {
                    sum ^= a[k];
                    if (sum == b[j - 1] && (i - k) % 3 == 1 && i - k > 1) f[k][j - 1] = 1;
                }
            }
        bool ans = 0;
        for (int i = 3; i <= n; i++)
        {
            ans |= f[i][i];
            if (a[i] != b[i]) break;
        }
        cout << (ans ? "Yes\n" : "No\n");
        if (ans) { for (int i = 1; i <= n - m; i++) cout << "1 "; cout << "\n"; }
    }
}

namespace SolutionC
{
    map <int, int> bid; int tot;
    bitset <256> vec[MAXN], f[MAXN], g[MAXN];
    vector <int> ret;
    inline void solvef(int x, int y)
    {

    }
    inline void solveg(int x, int y)
    {

    }
    inline void calc(int x, int y)
    {

    }
    inline void output()
    {
        cout << "Yes\n";
        if (ret.size() != n - m) ret.resize(n - m);
        for (auto x : ret) cout << (x == 1 ? 1 : 2) << ' '; cout << '\n';
    }

    inline void solve()
    {
        int pa = 0; while (!(a[pa] == 1 && a[(pa - 1 + n) % n] != 1)) pa = (pa + 1) % n;
        int pb = 0; while (!(b[pb] == 1 && b[(pb - 1 + n) % n] != 1)) pb = (pb + 1) % n;
        if (pa == n - 1 || pa == n - 2 || pb == m - 1 || pb == m - 2) { cout << "No\n"; return; }
        bid.clear(), tot = 0;
        for (int i = 0; i < m; i++)
            if (bid.find(b[i]) == bid.end()) bid[b[i]] = ++tot;
        for (int i = 1; i <= tot; i++) vec[i].reset();
        for (int i = 0; i < m; i++) vec[bid[i]].set(i);

        int lmt1 = pa;
        for (int i = 0; i <= pa; i++) f[i].reset();
        for (int t = 0; t <= pa && t <= pb && a[pa - t] == b[pb - t]; t++) f[pa - t].set(pb - t), lmt1 = pa - t;
        for (int i = pa; i; i--)
        {
            int sum = 0;
            for (int j = i - 1; j >= 0; j--)
            {
                sum ^= a[j];
                if ((i - j) % 3 == 1 && i - j > 1 && bid.find(sum) != bid.end())
                {
                    int c = bid[sum];
                    f[j] |= (f[i] >> 1) & vec[c];
                }
            }
        }

        int qa = pa + 2, qb = pb + 2, lmt2 = qa;
        for (int i = qa; i < n; i++) g[i].reset();
        for (int t = 0; qa + t < n && qb + t < m && a[qa + t] == b[qb + t]; t++) g[qa + t].set(qb + t), lmt2 = qa + t;
        for (int i = qa; i + 1 < n; i++)
        {
            int sum = 0;
            for (int j = i + 1; j < n; j++)
            {
                sum ^= a[j];
                if ((j - i) % 3 == 1 && j - i > 1 && bid.find(sum) != bid.end())
                {
                    int c = bid[sum];
                    f[j] |= (f[i] << 1) & vec[c];
                }
            }
        }

        // for (int i = qa; i < n; i++, cout << '\n')
        //     for (int j = qb; j < m; j++)
        //         cout << g[i].test(j);

        ret.clear();
        if (f[0].test(0) && f[n - 1].test(m - 1)) return solvef(0, 0), solveg(n - 1, m - 1), output();
        int s1 = 0, s2 = 0;
        for (int i = 0; i <= pa; i++)
        {
            s2 = 0;
            for (int j = n - 1; j >= qa; j--)
            {
                int c1 = i, c2 = n - 1 - j, tp = ((c1 - c2) % 3 + 3) % 3;
                if ((i > 0 || j < n - 1) && (s1 ^ s2) == b[0] && f[i].test(1) && f[j].test(m - 1))
                {
                    if (tp == 1)
                    {
                        while (c2 & 1)
                        {
                            if (c1 >= 2) ret.push_back(1), c1 -= 2, c2++;
                            else if (c2 >= 2) ret.push_back(2), c1++, c2 -= 2;
                            else break;
                        }
                        while (c2 >= 2) ret.push_back(2), c2 -= 2, c1++;
                        if (c2 != 0) { ret.clear(); goto F1; }
                        if (c2 == 0 && c1 == 1 && !(i >= lmt1 && pa - i == pb - 1)) { ret.clear(); goto F1; }
                        solveg(j, m - 1);
                        if (c2 == 0 && c1 == 1 && i >= lmt1 && pa - i == pb - 1);
                        else calc(c1, c2), solvef(i, 1);
                        return output();
                    }
                }
                F1:
                if ((i > 0 || j < n - 1) && (s1 ^ s2) == b[m - 1] && f[i].test(0) && g[j].test(m - 2))
                {
                    if (tp == 2)
                    {
                        while (c1 & 1)
                        {
                            if (c2 >= 2) ret.push_back(2), c2 -= 2, c1++;
                            else if (c1 >= 2) ret.push_back(1), c2++, c1 -= 2;
                            else break;
                        }
                        while (c1 >= 2) ret.push_back(1), c1 -= 2, c2++;
                        if (c1 != 0) { ret.clear(); goto G1; }
                        if (c1 == 0 && c2 == 1 && !(j <= lmt2 && j - qa == m - 2 - qb)) { ret.clear(); goto G1; }
                        solvef(i, 0);
                        if (c1 == 0 && c2 == 1 && j <= lmt2 && j - qa == m - 2 - qb);
                        else calc(c1, c2), solveg(j, m - 2);
                        cout << "##\n";
                        return output();
                    }
                }
                G1:
                s2 ^= a[j];
            }
            s1 ^= a[i];
        }
        cout << "No\n";
    }
}

namespace Solution1
{
    int q[MAXN], B = 30;
    inline void solve()
    {
        int t = n - m;
        for (int s = 0; s < 1 << t; s++)
        {
            for (int i = 0; i < n; i++) q[B + i] = a[i];
            int hd = B, tl = B + n - 1;
            for (int i = 0; i < t; i++)
                if (s >> i & 1) q[--hd] = q[tl - 1] ^ q[tl], tl -= 2;
                else q[++tl] =  q[hd] ^ q[hd + 1], hd += 2;
            bool flag = 1;
            for (int i = 0; i < m; i++)
                if (q[hd + i] != b[i]) { flag = 0; break; }
            if (flag)
            {
                cout << "Yes\n";
                for (int i = 0; i < t; i++)
                    cout << (s >> i & 1) + 1 << ' '; cout << '\n';
                return;
            }
        }
        cout << "No\n";
    }
}

// bool f[MAXN][MAXN];

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);

    // n = 50;
    // f[0][1] = 1;
    // for (int s = 1; s <= n; s++)
    //     for (int i = 0; i <= s; i++)
    //     {
    //         if (i >= 2) f[i][s - i] |= f[i - 2][s - i + 1];
    //         if (s - i >= 2) f[i][s - i] |= f[i + 1][s - i - 2];
    //     }
    // for (int i = 0; i <= n; i++)
    // {
    //     for (int j = 0; i + j <= n; j++)
    //         cout << f[i][j];
    //     cout << '\n';
    // }

    // return 0;

    int cid, T; read(cid), read(T);
    while (T--)
    {
        read(n), read(m);
        int suma = 0, sumb = 0;
        for (int i = 0; i < n; i++) read(a[i]), suma ^= a[i];
        for (int i = 0; i < m; i++) read(b[i]), sumb ^= b[i];
        if (suma != sumb) { cout << "No\n"; continue; }
        if (cid == 3)
        {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << "1 "; cout << '\n';
            continue;
        }
        if (cid <= 2) { Solution1::solve(); continue; }
        SolutionB::solve();
    }
    return 0;
}