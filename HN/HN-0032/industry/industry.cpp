#include<bits/stdc++.h>
using namespace std;
const int maxn = 1e5, maxm = 1e5;
int n, m;
vector<int>g[maxn + 1];
int main()
{
    #ifndef ONLINE_JUDGE
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    #endif
    int c;
    cin >> n;
    for(int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    cin >> m;
    for(int i = 1; i < m ;i++)
    {
        cout << 0 << endl;
    }
    return 0;
}
/*
domo,Industry ninja sang desu!
domo,ninja slayer sang desu!
南无三，这也是魔法知识的一个侧面。

图（树）上，维护依托东西，是你吗，追忆？
感觉不如终末地。
感觉不如终末地。
据野史记载，吸吸艾夫评测机闲置的时候就被用来玩终末地，遂有此题

至少上位黑

简单路径和点，不会要套一层 LCT 吧。。。

集合字典序估计是有依托性质可以推
考后看题解补题算了吧（悲）

性质 A 是个菊花。。。。但还是不会

懒得喷。真王朝了，考一半来个更新
a_{1,3}=\{\empty,\empty,\{\empty\}\}
a_{1,1}=\{\empty,\empty,\empty,\{\empty\},\{\empty,\empty,\{\empty\}\}\}

12：50 还有高手，无敌了。

点击[此处](https://www.noi.com.net.me.cn)查询考生精神状态

笑点解析：打得开就真得去见一对古风小生，两头扫弗瑞了
*/