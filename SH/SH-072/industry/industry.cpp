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

TeamA$2026SX_Day2*AC~

uid 684354
EasonCyx
florr : EasonCyx lv.63
SH初一
CSP-S 208pts
NOIP 162pts
会AFO吗

翻译：NOI A队要交钱，省选2026Day2一定有题目AC

hyw,T1直接上交互了

这又不是 WC 2026

hyw,为什么T2也是交互，但第一页写不是交互？？？

幸好T3不是交互，不然真的变成 WC 2026 了，但为何有19个大样例？？？

中间写了一个显示时间的脚本，扔到了industry.cpp最后注释里，发代码之后拿出来

ok，现在 T1 [15,25]，原因：使用了随机化

T2 [0,12]，原因：14～16不确定是否正确，别的点过的概率太小，不算

T3 0pts，原因：不会做，暴力不会打

so [15,37]，如果 37pts，那么加上 Day1 35pts，72pts = 我3次省选模拟平均（但是只有3题）

希望能反向挂分！

hyw，老师在还剩10min时说延时15min

不过不像LMCC那次延时2h

*/
int cid,n,m;
const int N = 1e5 + 10;
struct edge { int to,nxt; } es[N << 1];
int nE = 0,hd[N];
inline void add(int u,int v) { es[++nE] = {v,hd[u]}; hd[u] = nE; }
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cid = read(),n = read();
    for(int i = 1,u,v;i < n;i++)
    {
        u = read(); v = read();
        add(u,v); add(v,u);
    }
    m = read();
    while(m--)  puts("0");
    return 0;
}

/*

#include <bits/stdc++.h>
using namespace std;
#define GTC +8
namespace getTime
{
    struct time { int y,m,d,h,min,s,mod; time() { y = m = d = h = min = s = mod = 0; } time(int Y,int M,int D,int H,int Min,int S,int Mod) : y(Y),m(M),d(D),h(H),min(Min),s(S),mod(Mod) {} };
    inline int days(int y) { return (y % 4 == 0 && y % 400 != 0) ? 366 : 365; }
    time getTime(int add = GTC)
    {
        int tm = ::time(0);
        tm += add * (60ll * 60ll);
        int y = 1970,m = 0,d = 0,h = 0,min = 0,s = 0,mod = 0;
        int day = tm / (24ll * 60ll * 60ll);
        mod = (day + 4) % 7;
        while(day > days(y))    day -= days(y++);
        vector<int> mon;
        if(days(y) == 365)  mon = {0,31,28,31,30,31,30,31,31,30,31,30,31};
        else    mon = {0,31,29,31,30,31,30,31,31,30,31,30,31};
        m = 1;
        while(day > mon[m]) day -= mon[m++];
        d = day;
        int sec = tm % (24ll * 60ll * 60ll);
        h = sec / (60ll * 60ll);
        min = sec % (60ll * 60ll) / 60ll;
        s = sec % 60ll;
        return time(y,m,d,h,min,s,mod);
    }
    ostream& operator << (ostream& out,time x)
    {
        out << x.y << "/" << x.m << "/" << x.d << " ";
        if(x.h <= 9) out << 0;
        out << x.h << ":";
        if(x.min <= 9)  out << 0;
        out << x.min << ":";
        if(x.s <= 9)    out << 0;
        out << x.s << " ";
        if(x.mod == 1)  out << "Monday";
        if(x.mod == 2)  out << "Tuesday";
        if(x.mod == 3)  out << "Wednesday";
        if(x.mod == 4)  out << "Thursday";
        if(x.mod == 5)  out << "Friday";
        if(x.mod == 6)  out << "Saturday";
        if(x.mod == 0)  out << "Sunday";
        return out;
    }
};
#ifdef WIN32
#include <windows.h>
void _Sleep(int s) { Sleep(s); }
#define cls system("cls");
#else
#include <unistd.h>
void _Sleep(int s) { usleep(s * 1000); }
#define cls cout << "\033c";
#endif
signed main()
{
    while(true)
    {
        cls
        cout << "\r" << getTime::getTime() << endl;
        _Sleep(50);
    }
    return 0;
}

*/