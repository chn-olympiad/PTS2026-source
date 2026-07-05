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

星图铺就的,未必是归途。
但有人循着它,便不算迷路。
*/

#include "starmap.h"
#include <bits/stdc++.h>

#define pb push_back
#define fi first
#define se second

using ll = long long;
using ull = unsigned long long;

using namespace std;

const int N = 510;

int aims[N][N];
int mode;

void preworkBF () {
       
}

namespace BF {

vector < vector <int> > 

void main (int n, int k, int p) {
    int ans = 0;    
    
    while (p --) {
        search ();
    }
}
}

namespace bangbangt {
void main (int n, int k, int p) {

}
}

void starmap (int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for (int i = 1; i <= n; i ++) for (int j = 1; j <= n j ++) aims[i][j] = 0;
    for (int i = 0; i < m; i ++) aims[ u[i] ][ v[i] ] = aims[v[i]][u[i]] = 1;
    vector < vector < pair <int, int> > > adj (n + 5);
    for (int i = 1; i <= n; i ++) {
        for (int j = i + 1; j <= n; j ++)

    }
}

void init (int c, int t) {
    if (c <= 4) mode = 1;
    else if (c <= 7) mode = 2;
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

好好假装 我已经把你忘掉
*/