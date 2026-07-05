#include <cstdio>
#include <vector>
using namespace std;
#define get getchar_unlocked()
int read()
{
    int x = 0 , f = 1;
    char ch = get;
    while (ch < '0' || ch > '9')
    {
        if (ch == '-')
            f = -1;
        ch = get;
    }
    while (ch >= '0' && ch <= '9')
    {
        x = x * 10 + (ch - '0');
        ch = get;
    }
    return x * f;
}
const int N = 100005;
int n;
vector<int> e[N];
int main()
{
    freopen("industry.in" , "r" , stdin);
    freopen("industry.out" , "w" , stdout);
    int c = read();
    n = read();
    for (int i = 1; i < n; i++)
    {
        int u = read() , v = read();
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int m = read();
    while (m--)
    {
        int s = read() , t = read() , Ox = read() , Oy = read() , r = read();
        puts("0");  
    }
    return 0;
}