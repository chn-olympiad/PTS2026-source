#include <bits/stdc++.h>
using namespace std;
#define getchar() p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1000000, stdin), p1 == p2) ? EOF : *p1++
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
int tcid;
int n;
namespace test1
{
    // vector<int> a[100020];

    void solve()
    {
    }
};
namespace test2
{
    void solve()
    {
    }
};
namespace test56
{
    void solve()
    {
    }
};
int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    read(tcid);
    if (tcid <= 1)
        test1::solve();
    else if (tcid <= 2)
        test2::solve();
    else if (5 <= tcid && tcid <= 6)
        test56::solve();
    return 0;
}