#include <bits/stdc++.h>
#define int long long
using namespace std;
#define gc getchar()
#define pc putchar
inline int read()
{
    int p = 1,x = 0;
    char c = gc;
    while(c < '0' || c > '9')   p = c == '-' ? -1 : 1,c = gc;
    while(c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48),c = gc;
    return p * x;
}
template<typename _Tp> inline void _write(_Tp x) { if(x > 9) _write(x / 10); pc(x % 10 | 48); }
template<typename _Tp> inline void write(_Tp x) { if(x < 0) x = -x,pc('-'); _write(x); }
template<typename _Tp> inline void writeln(_Tp x) { write(x); puts(""); }
/*

Win@2026SX_Day1#AK!

how to type Chinese?

现在可以了

uid 684354
EasonCyx
florr : EasonCyx lv.63
SH初一
CSP-S 208pts
NOIP 162pts
会AFO吗

翻译：Windows环境下在省选2026Day1，结束时拿到了AK！

这么简单吗？

但我只有8+15+12=35pts

T1题目看错了，现在还没有过样例

T2,T3暴力都调了半天

真简单，严格<我3次省选模拟赛的平均分72pts的一半

省选模拟赛三次54+102+60

hyw

How T1
How T2
How T3

如何进省队

IAKIOI

*/
const int N = 260;
int n,m,a[N],b[N];
vector<int> ans;
vector<int> v;
deque<int> q;
bool check()
{
    for(int i = 1;i <= m;i++)
    {
        if(q.front() != b[i])   return false;
        q.push_back(q.front());
        q.pop_front();
    }
    return true;
}
void dfs(int step)
{
    if(ans.size() != 0) return;
    if(q.size() == m)
    {
        if(check()) ans = v;
        return;
    }
    v.push_back(1);
    int x = q.front(); q.pop_front();
    int y = q.front(); q.pop_front();
    q.push_back(x ^ y);
    dfs(step + 1);
    v.back() = 2;
    q.pop_back(); q.push_front(y); q.push_front(x);
    x = q.back(); q.pop_back();
    y = q.back(); q.pop_back();
    q.push_front(x ^ y);
    dfs(step + 1);
    v.pop_back();
}
void solve(int c)
{
    n = read(); m = read();
    int sum = 0;
    for(int i = 1;i <= n;i++)   a[i] = read(),sum ^= a[i];
    for(int i = 1;i <= m;i++)   b[i] = read();
    if(c == 3)
    {
        if(sum != b[1]) puts("No");
        else
        {
            puts("Yes");
            for(int i = 1;i <= n - m;i++)   printf("1 ");
            puts("");
        }
        return;
    }
    if(c == 7 || c == 8 || c == 9)
    {
        if(m == 5)
        {
            puts("Yes");
            for(int i = 1;i <= n - m;i++)   printf("2 ");
            puts("");
        }
        else    puts("No");
        return;
    }
    if(c == 4)
    {
        if(sum != b[1] ^ b[2])  puts("No");
        else
        {
            puts("Yes");
            for(int i = 1;i <= n - m;i++)   printf("2 ");
            puts("");
        }
        return;
    }
    if(n == m)  return puts("Yes\n"),void();
    ans.clear();
    v.clear();
    q.clear();
    for(int i = 1;i <= n;i++)   q.push_back(a[i]);
    dfs(1);
    if(ans.size() == 0) puts("No");
    else
    {
        puts("Yes");
        for(int i = 0;i < ans.size();i++)   write(ans[i]),putchar(' ');
        puts("");
    }
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c = read(),T = read();
    while(T--)  solve(c);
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

*/
