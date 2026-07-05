#include<bits/stdc++.h>
#define int long long 
#define rep(i,x,y) for(int i=x;i<=y;i++)

using namespace std;
inline int read() {
    int res=0,fs=1;
    char c=getchar();
    while(!(c>='0'&&c<='9')) {
        if(c=='-') fs=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9')
}
int tmp;
int n;
vector<int>G[114514];
int f[5050][5050];
int sz[114514];
int dep[1145141];
int Fa[114514];
void dfs(int u,int fa) {
    sz[u]=1;
    dep[u]=dep[fa]+1;
    Fa[u]=fa;
    for(int i=0;i<G[u].size();i++) {
        int v=G[u][i];
        if(v==fa) continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
    if(sz[u]==1) {
        f[u][1]=1;//初始化长度为 1 的
    }
}
/*
定义 f[i][j] 表示以 i 开头的节点,有长度为 j 的重联的期望
*/

void dfs2(int u,int fa) {
    int cnt=0;
    for(int i=0;i<G[u].size();i++) {
        int v=G[u][i];
        if(v==fa) continue;
        dfs2(v,u);
        
        cnt++;
    }
    
    for(int l=1;l<=n;l++) {
        int cnt=0;
        for(int i=0;i<G[u].size();i++) {
            int v=G[u][i];
            if(v==fa) continue;
            cnt+=(f[v][l-1]!=0);
            //f[i][l]
          //  f[u][l]=qp(cnt,mod-2)*f[v][l-1];//选择它！ 但是假如根本就没有，还需要加入 cnt 吗？
            //THINGKING CAREFULLY   
        }

        for(int i=0;i<G[u].size();i++) {
            int v=G[u][i];
            if(v==fa) continue;  
            f[u][l]=qp(cnt,mod-2)*f[v][l-1];//1/cnt 的概率会选到他
        }
        
    }
}
int g[5050][5050];
/*
g[i][l] 表示以 i 结尾，前面重联的总长是 j 的概率
需要考虑不是重联
这是一个背包，可以试着优化
。。。。好吧这做不了。死了
*/
// void dfs3(int u,int fa) {
//     for(int i=0;i<G[u].size();i++) {
//         int v=G[u][i];
//         if(v==fa) continue;
//         //到根 Fa[Fa[..]]
//         int nowv=Fa[u];
//         while(nowv) {

//         }
//     }
//     for(int i=0;i<G[u].size();i++) {
//         int v=G[u][i];
//         if(v==fa) continue;
//         dfs3(v,u);
//     }

// }
void sol() {
    cin>>n;
    memset(sz,0,sizeof(sz));
    rep(i,1,n-1) {
        int u=read(),v=read();
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1,0);
    dfs2(1,0);
    dfs3(1,0);
    int sum=0;
    // rep(x,1,n) {
    //     int ans=0;
    //     for(int l=1;l<=n;l++) {
    //         ans+=(l-(dep[x]-1))*f[x][l];
    //         ans%=mod;
    //     }
    //     sum=(sum+ans)%mol
    //     // cout<<ans<<' ';
    // }
    // cout<<sum<<endl;
    /*
    我们要求的是 所有节点到根节点的简单路径所包含的轻边数量的期望值和

    */
}
signed main() {
    cin>>tmp;
    while(tmp--) {
        // cin>>n;
        sol();
    }

    return 0;
}
/*
论如何科学地学习文化课
语文
1. 写卷子
2. 认真阅读书籍
3. 背

数学

方法和二级结论并不多，搞完之后疯狂刷题

英语
1. 背作文
2. 卷子不写多。上课跟着老师记重点单词。准备本子。

物理
1. 跟着老师，要复盘笔记
2. 题在精不在多

化学
1. 先看一化复习课 or 现看讲解册，然后再做 53 一轮
2. 老师上课提问我就不会，我台菜了
3. 准备一个本子，记，背！
4. 看看学校是否组织竞赛生课程

地理
1. 尽早把选择性必修一的不会的东西补上来
2. 准备一个本子，记，背

总结
高二下的成绩可能会对羟基有比较重要的帮助。高二下就少摆一点了。
也争取拿到 MO 名额
（感觉不太可能）
*/