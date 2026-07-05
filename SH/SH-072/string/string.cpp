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
int n,k,len;
string ans;
string s,t;
bool check()
{
    if(t.find(s) == string::npos)   return false;
    int cnt = 0;
    for(int i = 0;i < t.size();i++)
        for(int j = i;j < t.size();j++)
            if(t.substr(i,j - i + 1) < s)
                cnt++;
    return cnt == k;
}
void dfs(int step)
{
    if(step == len + 1)
    {
        if(check()) ans = t;
        return;
    }
    t.push_back('0');
    dfs(step + 1);
    t.back() = '1';
    dfs(step + 1);
    t.pop_back();
}
void solve()
{
    n = read(); k = read();
    cin >> s;
    string str = "Impossible";
    for(len = 1;len <= 15;len++)
    {
        ans = "-1",t = "";
        dfs(1);
        if(ans != "-1") { str = ans; break; }
    }
    cout << str << endl;
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c = read(),T = read();
    while(T--)  solve();
    return 0;
}

/*

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/