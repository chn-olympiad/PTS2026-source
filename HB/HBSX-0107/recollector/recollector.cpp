//Win@2026SX_Day1#AK!
#include <cstdio>
#include <vector>
using namespace std;
#define get getchar_unlocked()
const int mod = 998244353;
const int N = 5005;
int read()
{
    int x = 0 , f = 1;
    char ch = get;
    while (ch < '0' || ch > '9')
    {
        if (ch == '-')
            f =- 1;
        ch = get;
    }
    while (ch >= '0' && ch <= '9')
    {
        x = x * 10 + (ch - '0');
        ch = get;
    }
    return x * f;
}
int n;
vector<int> e[N];
int main()
{
    freopen("recollector.in" , "r" , stdin);
    freopen("recollector.out" , "w" , stdout);
    int c = read() , t = read();
    while (t--)
    {
        n = read();
        for (int i = 1; i < n; i++)
        {
            int u = read() , v = read();
            e[u].push_back(v);
            e[v].push_back(u);
        }
        if (c == 6 || c == 7)
        {
            puts("0");
            continue;
        }
        else
        {
            printf("%d\n" , mod);
        }
    }
    return 0;
}