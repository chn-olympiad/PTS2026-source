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
#include "perm.h"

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

const int MAXN = 3e4 + 10;

void init(int c, int t)
{
    return;
}

int b[MAXN];

vector <int> perm(int n)
{
    vector <int> a(n, -1);
    int pre = n, pos = -1;
    for (int i = n - 2; i >= -1; i--)
    {
        int cur = (i < 0 ? 0 : query(0, i));
        if (cur != pre) a[i + 1] = cur, pre = cur;
        if (cur == 0) { pos = i + 1; break; }
    }
    pre = n;
    for (int i = 1; i <= pos; i++)
    {
        int cur = query(i, n - 1);
        if (cur != pre) a[i - 1] = cur, pre = cur;
    }
    for (int i = 0; i < n; i++) b[i] = -1;
    for (int i = 0; i < n; i++) if (a[i] >= 0) b[a[i]] = i;
    for (int i = 1, l = pos, r = pos, t = 0; i < n; i++) if (b[i] != -1)
    {
        if (b[i] < l)
        {
            for (int j = l - 1; j > b[i]; j--)
            {
                while (t < n && b[t] != -1) t++;
                a[j] = t, t++;
            }
            l = b[i];
        }
        else
        {
            for (int j = r + 1; j < b[i]; j++)
            {
                while (t < n && b[t] != -1) t++;
                a[j] = t, t++;
            }
            r = b[i];
        }
    }
    // for (auto x : a) cout << x << ' '; cout << '\n';
    return a;
}
