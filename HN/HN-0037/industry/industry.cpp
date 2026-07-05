#include<bits/stdc++.h>
using namespace std;
#define ull unsigned long long
mt19937_64 rd(114514);
array<ull,2> C1,C2,C3;
int tot;
const int maxn = 1e5+114;
int n,m;
map<int,int> id[maxn];
int root[maxn];
vector<int> E[maxn<<2],son[maxn<<2];
vector<int> Tr[maxn];
int In[maxn<<2];
array<ull,2> val[maxn<<2];//哈希值
map< array<ull,2>,int> rk;
int t;
bool cmp(int x,int y){
    if(rk.find(val[x])!=rk.end()&&rk.find(val[y])!=rk.end()) return rk[val[x]]>rk[val[y]];
    for(int i=0;i<min(son[x].size(),son[y].size());i++){
        if(val[son[x][i]]!=val[son[y][i]]) return cmp(son[x][i],son[y][i]);
    }
    return son[x].size()>son[y].size();
}//x 是否大于 y
struct node{
    int nd;
    node(int ND=0){
        nd=ND;
    }
    bool operator<(const node &x)const{
        return cmp(nd,x.nd);
    }
};
priority_queue<node> Q;
int ans[maxn];
int R[maxn];
vector< pair<int,int> > Ask[maxn];//id,y
int bit[maxn<<2];
void add(int u,int c){
    while(u>0) bit[u]+=c,u-=(u&(-u));
}
int pre(int u){
    int res=0;
    while(u<=tot) res+=bit[u],u+=(u&(-u));
    return res;
}
int Query[maxn];//每个点的状态
void dfs1(int u,int fa){
    //加入以 1 为根的答案
    for(int v:Tr[u]){
        if(v!=fa){
            Query[v]=rk[val[id[v][u]]];
            add(rk[val[id[v][u]]],1);
            dfs1(v,u);
        }
    }
}
void dfs2(int u,int fa){
    //换根到以 u 为根的情形
    //询问
    for(pair<int,int> now:Ask[u]){
        ans[now.first]=((pre(Query[now.second]+1)+1<=R[now.first])?1:0);
    }
    for(int v:Tr[u]){
        if(v!=fa){
            //删除 root[u] 和 id[v][u] 
            add(rk[val[root[u]]],-1);
            add(rk[val[id[v][u]]],-1);
            //加入 root[v] 和 id[u][v]
            add(rk[val[root[v]]],1);
            add(rk[val[id[u][v]]],1);
            Query[v]=rk[val[root[v]]];
            Query[u]=rk[val[id[u][v]]];
            dfs2(v,u);
            Query[v]=rk[val[id[v][u]]];
            Query[u]=rk[val[root[u]]];
            add(rk[val[root[u]]],1);
            add(rk[val[id[v][u]]],1);
            add(rk[val[root[v]]],-1);
            add(rk[val[id[u][v]]],-1);
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    for(int l=0;l<2;l++) C1[l]=rd(),C2[l]=rd(),C3[l]=rd();
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c;
    cin>>c;
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        Tr[u].push_back(v);
        Tr[v].push_back(u);
        id[u][v]=++tot;
        id[v][u]=++tot;
    }
    for(int i=1;i<=n;i++) root[i]=++tot;
    for(int u=1;u<=n;u++){
        for(int v:Tr[u]){
            //u 的父亲是 v
            for(int w:Tr[u]){
                if(w!=v){
                    E[id[w][u]].push_back(id[u][v]);
                    son[id[u][v]].push_back(id[w][u]);
                    In[id[u][v]]++;
                }
            }
        }
    }
    for(int u=1;u<=n;u++){
        for(int v:Tr[u]){
            E[id[v][u]].push_back(root[u]);
            son[root[u]].push_back(id[v][u]);
            In[root[u]]++;
        }
    }
    for(int i=1;i<=tot;i++){
        if(In[i]==0){
            if(rk.find(val[i])==rk.end()) rk[val[i]]=++t;
            Q.push(node(i));
        }
    }
    while(Q.size()>0){
        int u=Q.top().nd;
        Q.pop();
        for(int l=0;l<2;l++) val[u][l]=(val[u][l]*C1[l])+(val[u][l]^C3[l])+C2[l];
        if(rk.find(val[u])==rk.end()) rk[val[u]]=++t;
        sort(son[u].begin(),son[u].end(),cmp);
        for(int v:E[u]){
            for(int l=0;l<2;l++) val[v][l]+=val[u][l];
            In[v]--;
            if(In[v]==0){
                sort(son[v].begin(),son[v].end(),cmp);
                Q.push(node(v));
            }
        }
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,ox,oy;
        cin>>s>>t>>ox>>oy>>R[i];
        Ask[s].push_back({i,t});
    }
    dfs1(1,0);
    //加入根的贡献
    Query[1]=rk[val[root[1]]];
    add(rk[val[root[1]]],1);
    dfs2(1,0);
    for(int i=1;i<=m;i++) cout<<ans[i]<<"\n";
    return 0;
}
/*
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
1
7 5 0 0 6
*/