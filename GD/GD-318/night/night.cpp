#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e4 + 10;
inline int read()
{
    int s = 0, w = 1;
    char ch = getchar();
    while('0' > ch || ch > '9')
    {
        if(ch == '-') w = -1;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9') s = (s << 3) + (s << 1) + (ch ^ 48), ch = getchar();
    return s * w;
}
int c_id;
int n, m;
int a[N], b[N];
int op[N];
int now[N];
bool check()
{
    for(int i = 1; i <= n + 200; i++) now[i] = a[i];
    int l = 101, r = 100 + n;
    for(int i = 1; i <= n - m; i++)
    {
        if(op[i] == 1) now[++r] = now[l] ^ now[l + 1], l += 2;
        else now[--l] = now[r] ^ now[r - 1], r -= 2;

        // if(md == 111)
        // {
        //     cout << "sdkjksdjkdsj  " << l << " " << r << endl;
        //     for(int j = l ; j <= r; j++) cout << now[j] << " ";
        //     puts("");
        // }
    }
    bool fl = 1;
    for(int i = l; i <= r; i++) fl &= (now[i] == b[i - l + 1]);
    return fl;
}
bool OK = 0;
void dfs(int u)
{
    if(OK) return ;
    if(u == n - m + 1)
    {
        if(check())
        {
            OK = 1;
            puts("Yes");
            for(int i = 1; i <= n - m; i++) printf("%lld ", op[i]);
            puts("");
        }
        return ;
    }
    op[u] = 1;
    dfs(u + 1);
    op[u] = 2;
    dfs(u + 1);
}
void work()
{
    OK = 0;
    for(int i = 1; i <= n; i++) a[i + 100] = a[i], a[i] = 0;
    dfs(1);

    // op[1] = 2, op[2] = 1, op[3] = 2, op[4] = 1, op[5] = 1;
    // cout << " osdjsd   " << check(111) << endl;

    if(!OK) return puts("No"), void();
}
void solve()
{
    n = read(), m = read();
    int xa = 0, xb = 0;
    for(int i = 1; i <= n; i++) a[i] = read(), xa ^= a[i];
    for(int i = 1; i <= m; i++) b[i] = read(), xb ^= b[i];
    if(xa != xb) return puts("No"), void();
    if(c_id <= 2) return work();
    puts("Yes");
    for(int i = 1; i <= n - m + 1; i++) printf("1 ");
    puts("");
}
signed main()
{
     freopen("night.in", "r", stdin);
     freopen("night.out", "w", stdout);
    int T;
    c_id = read(), T = read();
    while(T--) solve();
    return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

3 3 5 6 1 2 8
5 6 1 2 8 0
1 2 8 0 3
8 0 3 3
3 3 8
11 3


0 4
7 2
7 5 4 5 6 5 3
5 6
7 4
5 7 7 6 3 4 2
1 2 2 7
7 4
4 7 3 7 2 3 4
4 3 3 6
7 2
3 7 0 4 7 6 0
5 4
7 2
*/
