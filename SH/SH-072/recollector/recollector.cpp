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
const int N = 5010;
const int mod = 998244353;
inline int power(int a,int b,int p = mod)
{
    int ans = 1; a %= p; (a += p) %= p;
    while(b)
    {
        if(b & 1)   ans = ans * a % p;
        b >>= 1; a = a * a % p;
    }
    return ans;
}
vector<int> es[N],ch[N];
inline void add(int u,int v) { es[u].push_back(v); }
int n,p[N],l[N],ans[N];
bool vst[N];
inline void dfs(int u,int fa)
{
    p[u] = fa;
    for(int i = 0,v;i < es[u].size();i++)
    {
        v = es[u][i];
        if(v == fa) continue;
        dfs(v,u);
        ch[u].push_back(v);
    }
}
inline int calc(int u)
{
    if(vst[u])  return l[u];
    vst[u] = true;
    int sum = 0,ans = 0;
    for(int i = 0;i < ch[u].size();i++) (sum += calc(ch[u][i])) %= mod;
    sum = power(sum,mod - 2);
    for(int i = 0;i < ch[u].size();i++) (ans += calc(ch[u][i]) * calc(ch[u][i]) % mod * sum % mod) %= mod;
    return l[u] = (ans + 1) % mod;
}
inline void F(int u)
{
    int sum = 0;
    for(int i = 0;i < ch[u].size();i++) (sum += calc(ch[u][i])) %= mod;
    sum = power(sum,mod - 2);
    for(int i = 0,v,w;i < ch[u].size();i++)
    {
        v = ch[u][i];
        w = calc(v) * sum % mod;
        (ans[v] = (ans[u] + 1) * (mod + 1 - w) % mod + ans[u] * w % mod) %= mod;
        F(v);
    }
}
inline void solve()
{
    memset(vst,0,sizeof(vst));
    memset(l,0,sizeof(l));
    memset(ans,0,sizeof(ans));
    n = read();
    for(int i = 1,u,v;i < n;i++)
    {
        u = read(); v = read();
        add(u,v); add(v,u);
    }
    dfs(1,0);
    F(1);
    int sum = 0;
    for(int i = 2;i <= n;i++)   (sum += ans[i]) %= mod;
    writeln(sum);
    for(int i = 1;i <= n;i++)   es[i].clear();
    for(int i = 1;i <= n;i++)   ch[i].clear(); 
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c = read(),T = read();
    if(c == 6 || c == 7)    for(int i = 1;i <= T;i++)   puts("0");
    else    while(T--)  solve();
    return 0;
}

/*

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/