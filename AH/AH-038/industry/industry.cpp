/*
last dance.

TeamA$2026SX_Day2*AC~

某一天你走进了我的生命 
谢谢你曾经是我的几分之几

那是泪光 那力量 我不想再去抵挡
面对希望 逆着光 感觉爱存在的地方
一直就在 我身旁

你和我曾有茫茫的羽毛 跳着名为青春的舞蹈
不知道未来 不知道烦恼 不知道世界有角
*/

#include <bits/stdc++.h>

#define pb push_back
#define fi first
#define se second

using ll = long long;
using ull = unsigned long long;

using namespace std;

const int N = 1e5 + 10;

int n;
vector <int> g[N];

namespace flower {

int cnt[N];

int main () {

    scanf ("%d", &n); 
    for (int i = 1, u, v; i < n; i ++) scanf ("%d%d", &u, &v), g[u].pb (v), g[v].pb (u), cnt[u] ++, cnt[v] ++;
    int cent = 0; for (int i = 1; i <= n; i ++) if (cnt[i] > 1) cent = i;
    int q; scanf ("%d", &q);
    
    auto getans = [&](int x, int y, int r) -> int {
        if (x == cent) {
            if (y == cent) return 1 <= r;
            else           return 2 <= r;
        } else {
            if (y == cent) return 2 <= r;
            else if (x == y)return 1 <= r;
            else            return 3 <= r;
        }
    };
    
    while (q --) {
        int s, t, ox, oy, r;
        scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        int res = 0;
        if (!ox && !oy) res = getans (s, t, r);
        else if (ox && !oy) {
            if (s == t) res = getans (s, t, r);
            else if (t == cent || s == cent) res = getans (s, t, r) + getans (t, t, r);
            else res = getans (s, t, r) + getans (cent, t, r) + getans (t, t, r);
        } else if (!ox && oy) {
            if (s == t) res = getans (s, t, r);
            else if (s == cent) res = getans (s, t, r) + getans (s, s, r);
            else if (t == cent) res = getans (s, t, r) + getans (s, s, r);
            else res = getans (s, t, r) + getans (s, cent, r) + getans (s, s, r);
        } else {
            if (s == t) res = getans (s, t, r);
            else if (s == cent || t == cent) res = getans (s, t, r) + getans (t, t, r) + getans (t, s, r) + getans (s, s, r);
            else res = getans (s, t, r) + getans (cent, t, r) + getans (t, t, r) + getans (s, cent, r) + getans (cent, cent, r) + getans (t, cent, r) + getans (s, s, r) + getans (cent, s, r) + getans (t, s, r);
        }
        printf ("%d\n", res);
    }


    return 0;
}
}

/*
我的小时候 吵闹人性的时候
我的外婆总会唱歌哄我
夏天的午后 老老的歌安慰我
那首歌 好像这样唱的
天黑黑 欲落雨
天黑黑 黑黑

离开小时候 有了自己的生活
新鲜的歌新鲜的念头
任性和冲动 无法控制的时候
我忘记 还有这样的歌
天黑黑 欲落雨
天黑黑 黑黑

我爱上让我奋不顾身的一个人
我以为这就是我所追求的世界
然而横冲直撞 被误解被骗
是否成人的世界背后总有残缺

我走在每天必须面对的分岔路
我怀念过去单纯美好的小幸福
爱总是让人哭 让人觉得不满足
天空好大却看不清楚 好孤独
*/

namespace Root {

int pa[20][N], dep[N];

void dfs (int u) {
    dep[u] = dep[ pa[0][u] ] + 1;
    for (int i = 1; i <= 18; i ++) pa[i][u] = pa[i - 1][ pa[i - 1][u] ];
    for (auto& v : g[u]) if (v != pa[0][u]) pa[0][v] = u, dfs (v);
}

int lca (int u, int v) {
    if (dep[u] < dep[v]) swap (u, v);
    for (int i = 18; ~i; i --) if (dep[ pa[i][u] ] >= dep[ v ]) u = pa[i][u];
    if (u == v) return u;
    for (int i = 18; ~i; i --) if (pa[i][u] != pa[i][v]) u = pa[i][u], v = pa[i][v];
    return pa[0][v];
}

int main () {
    scanf ("%d", &n);
    for (int i = 1, u, v; i < n; i ++) scanf ("%d%d", &u, &v), g[u].pb (v), g[v].pb (u);
    dfs (1);
    int q; scanf ("%d", &q);
    while (q --) {
        int x, y, ox, oy, r;
        scanf ("%d%d%d%d%d", &x, &y, &ox, &oy, &r);
        int res = 0;
        if (!ox && !oy) res = (x == y);
        else if (ox && oy) res = dep[x] + dep[y] - dep[lca (x, y)] * 2 + 1;
        else res = 1;
        printf ("%d\n", res); 
    }

    return 0;
}
}

int main (void) {

    freopen ("industry.in", "r", stdin);
    freopen ("industry.out", "w", stdout);

    int c; scanf ("%d", &c);
    if (c == 1) return flower :: main ();
    if (c == 2) return Root :: main ();

    return 0;
}

/*
想把你写成一首歌 想养一只猫
想要回到每个场景 拨慢每只表

我们都要把自己照顾好 好到遗憾无法打扰

刮风这天 我试过我着你手
但偏偏 雨渐渐 大到我看你不见
还要多就 我才能在你身边
等到放晴的那天也许我会比较好一点
从前从前 有个人爱你很久
但偏偏 风渐渐 把距离吹得好远
好不容易 又能再多爱一天
但故事的最后你好像还是说了 拜拜

那一天你离开了我的生命 
谢谢你曾经是我的几分之几
*/