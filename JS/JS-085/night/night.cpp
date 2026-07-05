#include <bits/stdc++.h>
using namespace std;
#define getchar() p1 == p2 && (p2 = p1 + fread(buf, 1, 1000000, stdin), p1 == p2) ? EOF : *p1++
char buf[1000000], *p1 = buf, *p2 = buf;
template <typename T>
void read(T &x)
{
    x = 0;
    int f = 1;
    char c = getchar();
    for (; c < '0' || c > '9'; c = getchar())
        if (c == '-')
            f = -f;
    for (; c >= '0' && c <= '9'; c = getchar())
        x = x * 10 + (c ^ '0');
    x *= f;
}
template <typename T, typename... Args>
void read(T &x, Args &...y)
{
    read(x);
    read(y...);
}
using ll = long long;
namespace brute
{
    int n, m;
    int a[320];
    int b[320];
    deque<int> c;
    void solve()
    {
        read(n, m);
        for (int i = 1; i <= n; i++)
            read(a[i]);
        for (int i = 1; i <= m; i++)
            read(b[i]);
        for (int S = 0; S < 1 << (n - m); S++)
        {
            while (!c.empty())
                c.pop_back();
            for (int i = 1; i <= n; i++)
                c.push_back(a[i]);
            for (int j = 0; j < n - m; j++)
            {
                if (S >> j & 1)
                {
                    int x = c.front();
                    c.pop_front();
                    int y = c.front();
                    c.pop_front();
                    c.push_back(x ^ y);
                }
                else
                {
                    int x = c.back();
                    c.pop_back();
                    int y = c.back();
                    c.pop_back();
                    c.push_front(x ^ y);
                }
            }
            bool same = 1;
            for (int i = 1; i <= m; i++)
            {
                int x = c.front();
                c.pop_front();
                if (x != b[i])
                {
                    same = 0;
                    break;
                }
            }
            if (same)
            {
                cout << "Yes" << '\n';
                for (int j = 0; j < n - m; j++)
                {
                    if (S >> j & 1)
                        cout << 1 << ' ';
                    else
                        cout << 2 << ' ';
                }
                cout << '\n';
                return;
            }
        }
        cout << "No" << '\n';
    }
};
namespace oooo
{
    int n, m;
    int a[320];
    int b[320];
    deque<int> c;
    void solve()
    {
        read(n, m);
        for (int i = 1; i <= n; i++)
            read(a[i]);
        for (int i = 1; i <= m; i++)
            read(b[i]);
        int x = 0;
        for (int i = 1; i <= n; i++)
            x ^= a[i];
        if (x == b[1])
        {
            cout << "Yes" << '\n';
            for (int j = 0; j < n - m; j++)
                cout << 1 << ' ';
            cout << '\n';
            return;
        }
        cout << "No" << '\n';
    }
};
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t;
    read(c, t);
    while (t--)
    {
        if (c <= 2)
            brute::solve();
        else if (c <= 3)
            oooo::solve();
    }
    return 0;
}
/*
g++ checker.cpp -o checker -std=gnu++14 -O2 -static
./checker night1.in night.out
*/