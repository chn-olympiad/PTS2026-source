// GZ-030 幸进尧 云城中学
#include <bits/stdc++.h>
using namespace std;

namespace IO
{
    constexpr int S = 1 << 20;
    char b1[S], *p1, *p2;
    #define G (p1 == p2 && (p2 = (p1 = b1) + fread(b1, 1, S, stdin), p1 == p2) ? EOF : *p1 ++)

    int R()
    {
        int x = 0, c = G;
        while (!isdigit(c)) c = G;
        while (isdigit(c)) x = x * 10 + (c & 15), c = G;
        return x;
    }

    string RS()
    {
        string s; char c = G;
        while (isspace(c)) c = G;
        while (!isspace(c)) s.push_back(c), c = G;
        return s;
    }
}
using IO::R;

struct T4 {int i, j, k, l;};
constexpr int N = 205, M = 3005, L = 80;
constexpr int B = N * M * L * 2, Bi = M * L * 2, Bj = L * 2;

int n, m;
string str;
int nxt[N], ext[N], len[N];
int sum[N], val[N], wei[N];
int hh, tt, pre[B], que[B];
bitset <B> vis;
int finid;

int encode(int i, int j, int k, int l)
{
    return i * Bi + j * Bj + k * 2 + l;
}

T4 decode(int x)
{
    return T4 {x / Bi, x / Bj % M, x / 2 % L, x & 1};
}

int update(int i, int j, int k, int l)
{
    if (j > m) return 0;
    int id = encode(i, j, k, l);
    if (j + sum[i] == m && l) return pre[id] = que[hh], finid = id, 1;
    if (!vis[id]) vis[id] = 1, pre[id] = que[hh], que[tt ++] = id;
    return 0;
}

void solve()
{
    n = R(), m = R();
    str = "#" + IO::RS();

    // if (n == 1)
    // {
    //     if (str[1] == '0') puts("Impossible");
    //     else
    //     {
    //         string res(m, '0');
    //         res.push_back('1');
    //         puts(res.c_str());
    //     }
    //     return;
    // }

    memset(nxt, 0, sizeof(nxt)), memset(ext, 0, sizeof(ext)), memset(len, 0, sizeof(len));
    memset(sum, 0, sizeof(sum)), memset(val, 0, sizeof(val)), memset(wei, 0, sizeof(wei));
    for (int i = 2, j = 0, p = 0, r = 0; i <= n; i ++)
    {
        while (j && str[j + 1] != str[i]) j = nxt[j];
        if (str[j + 1] == str[i]) ++j;
        nxt[i] = j;

        ext[i] = nxt[i];
        while (ext[i] && str[ext[i] + 1] != (str[i + 1] ^ 1)) ext[i] = nxt[ext[i]];
        if (str[ext[i] + 1] == (str[i + 1] ^ 1)) ++ext[i];

        if (i <= r) len[i] = min(len[1 + i - p], r - i + 1);
        while (len[i] <= n - i && str[1 + len[i]] == str[i + len[i]]) ++len[i];
        if (i + len[i] - 1 > r) p = i, r = i + len[i] - 1;
    }
    for (int i = 1; i <= n; i ++)
    {
        sum[i] = i - (i == n);
        for (int j = 2; j <= i; j ++)
            if (j + len[j] - 1 >= i || str[j + len[j]] < str[len[j] + 1])
                sum[i] += i - j + 1;
            else sum[i] += len[j];
    }
    for (int i = 1; i < n; i ++)
    {
        val[i] = i, wei[i] = str[i + 1] == '1';
        for (int j = 2; j <= i - ext[i]; j ++)
            if (str[len[j] + 1] == '0') val[i] += len[j];
            else val[i] += i - j + 1, ++wei[i];
    }
    for (char c : {'0', '1'})
    {
        int p = n + c - '0';
        str[n + 1] = c, ext[p] = 0;
        for (int i = 2; i <= n; i ++)
            if (len[i] == n - i + 1 && str[len[i] + 1] == c)
                {ext[p] = n - i + 2; break;}
        if (!ext[p] && c == str[1]) ext[p] = 1;
        val[p] = n - 1;
        for (int i = 2; i <= n + 1 - ext[p]; i ++)
            if (str[len[i] + 1] == '0') val[p] += len[i];
            else val[p] += n - i + 2, ++wei[p];
    }

    // for (int i = 1; i <= n + 1; i ++)
    //     cerr << i << ' ' << sum[i] << ' ' << len[i] << ' ' << ext[i] << ' ' << val[i] << ' ' << wei[i] << endl;

    vis.reset(), finid = -1;
    que[0] = encode(0, 0, 0, 0);
    for (hh = 0, tt = 1; hh < tt; hh ++)
    {
        auto [i, j, k, l] = decode(que[hh]);
        // cerr << i << ' ' << j << ' ' << k << ' ' << l << endl;
        if (!i)
        {
            if (update(str[1] == '0', j + k + (str[1] == '1'), k + (str[1] == '1'), l || ((str[1] == '0') == n))) break;
            if (update(str[1] == '1', j + k, k, l || ((str[1] == '0') == n))) break;
        }
        else if (i < n)
        {
            if (update(i + 1, j + k, k, l || i + 1 == n)) break;
            if (update(ext[i], j + val[i] + k, k + wei[i], l)) break;
        }
        else
        {
            if (update(ext[n], j + val[n] + k, k + wei[n], 1)) break;
            if (update(ext[n + 1], j + val[n + 1] + k, k + wei[n + 1], 1)) break;
        }
    }
    // cerr << endl;

    if (finid < 0) return puts("Impossible"), void();

    string res;
    auto [x, y, z, w] = decode(finid);
    while (finid)
    {
        // cerr << x << ' ' << y << ' ' << z << ' ' << w << endl;
        auto [i, j, k, l] = decode(pre[finid]);
        if (!i)
        {
            if ((str[1] == '0') == x && j + k + (str[1] == '1') == y && k + (str[1] == '1') == z && (l || ((str[1] == '0') == n)) == w)
                res.push_back('0');
            else res.push_back('1');
        }
        else if (i < n)
        {
            if (i + 1 == x && j + k == y && k == z && (l || i + 1 == n) == w)
                res.push_back(str[i + 1]);
            else res.push_back(str[i + 1] ^ 1);
        }
        else
        {
            if (ext[n] == x && j + val[n] + k == y && k + wei[n] == z && w)
                res.push_back('0');
            else res.push_back('1');
        }
        x = i, y = j, z = k, w = l, finid = pre[finid];
    }
    reverse(res.begin(), res.end());
    puts(res.c_str());
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int c = R(), t = R();
    while (t --) solve();

    cerr << 1.0 * clock() / CLOCKS_PER_SEC << "ms" << endl;

    return 0;
}