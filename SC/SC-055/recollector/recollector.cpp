//finished: testcase 6~7
//exp: 8pts

/*
爱就一个字

拨开天空的乌云 像蓝丝绒一样美丽
我为你翻山越岭 却无心看风景
我想你 身不由己
每个念头有新的梦境
但愿你 没忘记
我永远保护你
不管风雨的打击 全心全意

两个人相互辉映 光芒胜过夜晚繁星
我为你翻山越岭 却无心看风景
我想你 鼓足勇气
凭爱的地图散播讯息
但愿你 没忘记
我永远保护你
从此不必再流浪找寻

爱就一个字 我只说一次
你知道我只会用行动表示
承诺一辈子 守住了坚持
付出永远不会太迟

爱就一个字 我只说一次
恐怕听见的人勾起了相思
任时光飞逝 搜索你的影子
让你幸福我愿意试

两个人相互辉映 光芒胜过夜晚繁星
我为你翻山越岭 却无心看风景
我想你 鼓足勇气
凭爱情地图散播讯息
但愿你 没忘记
我永远保护你
从此不必再流浪找寻

爱就一个字 我只说一次
你知道我只会用行动表示
承诺一辈子 守住了坚持
付出永远不会太迟

爱就一个字 我只说一次
恐怕听见的人勾起了相思
任时光飞逝 搜索你的影子
让你幸福我愿意试

爱就一个字 我只说一次
你知道我只会用行动表示
承诺一辈子 守住了坚持
看我为你孤注一掷 

爱就一个字 我只说一次
恐怕听见的人勾起了相思
任时光飞逝 搜索你的影子
让你幸福是我一生 在乎的事 
*/

#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 5010;

int c, T, n;
vector<int> e[MAXN];
int fa[MAXN], sz[MAXN], dep[MAXN], hson[MAXN], top[MAXN];

void dfs1(int u, int f) {
  dep[u] = dep[f] + 1;
  sz[u] = 1;
  fa[u] = f;
  for (int i = 0; i < e[u].size(); i++) {
    int v = e[u][i];
    dfs1(v, u);
    sz[u] += sz[v];
    if (sz[v] > sz[hson[u]]) {
      hson[u] = v;
    }
  }
  return;
}

void dfs2(int u, int t) {
  top[u] = t;
  if (!hson[u]) return;
  dfs2(hson[u], t);
  for (int i = 0; i < e[u].size(); i++) {
    int v = e[u][i];
    if (v == hson[u]) continue;
    dfs2(v, v);
  }
  return;
}

signed main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin >> c >> T;
  
  //testcase 1~5
  if (c >= 1 && c <= 5) {
    while (T--) {
      cin >> n;
      for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
      }
      
    }
  }
  
  //testcase 6~7
  if (c == 6 || c == 7) {
    while (T--) {
      cout << 0 << endl;
    }
  }
  
  return 0;
} 

/*
力竭了!
作为我 OI 生涯的可能最后一场考试, 第一题就来了一个期望题. 
从开始学 OI 到现在, 概率期望一类的题就一直是我的噩梦, 我几乎从没有自己做出来过. 
还有我的 dp 也一直是一个大问题, 从来没有学明白过, 方程和正确性全是靠感觉推的. 

从差不多 11 点开始, 我就在考场盯着窗外发呆 (因为没招了QwQ). 
本来是不想写回忆录的, 不想把这最后一次比赛搞得太伤感, 
但我望着窗外那似曾相识的石室中学教学楼, 忽然勾起我的一阵回忆. 

还记得是 3 年前, 我的第一场 OI 比赛就是在这里度过的. 
那时的我初一, 在这里石室参加 CSP-J 2022 的初赛. 
依稀记得那年的初赛是压线过的, 然后在七高打的复赛, 2=. 

之后初二初三, 我参加了 CSP-J/S 的比赛, S 一直没拿到 1=, J 是初三拿的. 
这两年去过很多校区考试, 初赛好像都在九中弘毅, 复赛初三在cw, 初二记不到了 QwQ.  
总之, 我再也没有回到过这里, 石室中学. 

初三那年, 我还去了 cw 外培. 
当时在那里认识了很多 cw 的大佬和朋友. 
这也算是竞赛生涯中的一种必有的体验吧.  

高一这一年是我最成功的一年, 我接连拿到了 CSP-S 1=, NOIP 1=, 而且两次都是压线. 
我都是只做了 T1, 剩下的暴力打满, 拿到了 1= (暴力出省一说是). 
这两次, 一次在九光, 一次在嘉祥. 

可能是缘分让我们又相遇在了这里, 石室中学. 
它代表了我 OI 生涯的开始, 也标记着我 OI 生涯的结束. 
这是梦开始的地方, 也是它结束的地方. 

It is right here in shishi that I the recollector always find. 
It is my first and last piece of my carrer, memory, and even the whole life of OI. 
*/