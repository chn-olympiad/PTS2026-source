#include <bits/stdc++.h>
#define ll long long 
#define v1 first 
#define v2 second 
#define sc scanf 
#define pr printf
#define INF 0x3f3f3f3f3f3f3f3fll
#define IINF 0x3f3f3f3f
#define lowbit ((x)&(-(x)))
using namespace std;
const int N=1e5+5;
vector<int> v[N];
int fa[N],dep[N],top[N],sz[N],son[N];
void dfs1(int k,int f){
    fa[k]=f;sz[k]=1;
    dep[k]=dep[f]+1;
    for(auto y:v[k]){
        if(y==f)continue;
        dfs1(y,k);
        sz[k]+=sz[y];
        if(sz[son[k]]<sz[y])son[k]=y;
    }
}
void dfs2(int k,int tp){
    top[k]=tp;
    if(son[k])dfs2(son[k],tp);
    for(auto y:v[k]){
        if(y==fa[k]||y==son[k])continue;
        dfs2(y,y);
    }
}
int lca(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    return x;
}
int get_dis(int x,int y){
    return dep[x]+dep[y]-dep[lca(x,y)]*2;
}
vector<int> get_ln(int x,int y){
    vector<int> res;
    while(x!=y){
        if(dep[x]<dep[y])swap(x,y);
        res.push_back(x);
        x=fa[x];
    }
    res.push_back(x);
    return res;
}
const int M=2e3+5;
int res[M][M];
vector<pair<int,int>> mp;
vector<int> g[N];
int cmp(int x,int y){
    if(x==y)return 2;
    mp.push_back({x,y});
    if(res[x][y])return res[x][y];
    for(int i=0; i < min(g[x].size(),g[y].size()); i++){
        int rsl=cmp(g[x][i],g[y][i]);
        if(rsl==2)continue;
        res[x][y]=rsl,res[y][x]=4-rsl;
        return res[x][y];
    }
    if(g[x].size()<g[y].size())res[x][y]=1,res[y][x]=3;
    else if(g[x].size()==g[y].size())res[x][y]=res[y][x]=2;
    else res[x][y]=3,res[y][x]=1;
    return res[x][y];
}
void get_g(int k,int f){
    g[k].clear();
    for(auto y:v[k]){
        if(y==f)continue;
        get_g(y,k);g[k].push_back(y);
    }
    sort(g[k].begin(),g[k].end(),[=](int x,int y){return cmp(x,y)==3;});
}
map<int,int> res2[N];
int cmp2(int x,int y){
    if(x==y)return 2;
    if(res2[x][y]&&res2[y][x])return res2[x][y];
    for(int i=0; i < min(g[x].size(),g[y].size()); i++){
        int rsl=cmp2(g[x][i],g[y][i]);
        if(rsl==2)continue;
        res2[x][y]=rsl,res2[y][x]=4-rsl;
        return rsl;
    }
    if(g[x].size()<g[y].size())res2[x][y]=1,res2[y][x]=3;
    else if(g[x].size()==g[y].size())res2[x][y]=res2[y][x]=2;
    else res2[x][y]=3,res2[y][x]=1;
    return res2[x][y];
}
void get_g2(int k,int f){
    g[k].clear();
    for(auto y:v[k]){
        if(y==f)continue;
        get_g2(y,k);g[k].push_back(y);
    }
    sort(g[k].begin(),g[k].end(),[=](int x,int y){return cmp2(x,y)==3;});
}
map<int,bool> nr[N];
void get_nr(int k,int f){
    if(f){
        g[f].clear();
        res2[f].clear();
        res2[k].clear();
        for(auto y:v[f]){
            if(y==k)continue;
            g[f].push_back(y);
        }
        g[k].push_back(f);
        sort(g[f].begin(),g[f].end(),[=](int x,int y){return cmp2(x,y)==3;});
        sort(g[k].begin(),g[k].end(),[=](int x,int y){return cmp2(x,y)==3;});
    }
    for(int i=0; i < g[k].size(); i++){
        if(cmp2(g[k][0],g[k][i])==2)nr[k][g[k][i]]=1;else break;
    }
    for(auto y:v[k]){
        if(y==f)continue;
        get_nr(y,k);
    }
    if(f){
        g[k].clear();
        res2[k].clear();res2[f].clear();
        for(auto y:v[k]){
            if(y==f)continue;
            g[k].push_back(y);
        }
        g[f].push_back(k);
        sort(g[k].begin(),g[k].end(),[=](int x,int y){return cmp2(x,y)==3;});
        sort(g[f].begin(),g[f].end(),[=](int x,int y){return cmp2(x,y)==3;});
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int _;
    sc("%d",&_);
    // _=2;
    int n;
    sc("%d",&n);
    for(int i=1,x,y; i < n; i++){
        sc("%d%d",&x,&y);
        v[x].push_back(y);v[y].push_back(x);
    }
    dfs1(1,0);dfs2(1,1);
    int m;sc("%d",&m);
    if(_==1){
            int pos=1;
            for(int i=1; i <= n; i++)if(v[i].size()>1)pos=i;
        while(m--){
            int s,t,_x,_y,r;
            sc("%d%d%d%d%d",&s,&t,&_x,&_y,&r);
            vector<int> vv1,vv2;
            if(!_x)vv1.push_back(s);else vv1=get_ln(s,t);
            if(!_y)vv2.push_back(t);else vv2=get_ln(s,t);
            int ans=0;
            auto cmp=[=](int x,int y){if(x==y)return 1;if(x==pos||y==pos)return 2;return 3;};
            for(auto y:vv1){
                for(auto z:vv2){
                    ans+=cmp(y,z)<=r;
                }
            }
            pr("%d\n",ans);
        }
        return 0;
    }
    if(_==2){
        while(m--){
            int s,t,x,y,r;
            sc("%d%d%d%d%d",&s,&t,&x,&y,&r);
            if(x&&y){
                pr("%d\n",get_dis(s,t)+1);
            }
            else if(x||y){
                pr("1\n");
            }
            else if(s==t){
                pr("1\n");
            }else pr("0\n");
        }
        return 0;
    }
    if(_==3||_==4){
        get_g2(1,0);
        get_nr(1,0);
        while(m--){
            int s,t,_x,_y,r;
            sc("%d%d%d%d%d",&s,&t,&_x,&_y,&r);
            if(s==t||nr[s][t])pr("1\n");else pr("0\n");
        }
        return 0;
    }
    // if(_==5||_==6){
        while(m--){
            int s,t,_x,_y,r;
            sc("%d%d%d%d%d",&s,&t,&_x,&_y,&r);
            for(auto y:mp)res[y.v1][y.v2]=res[y.v2][y.v1]=0;mp.clear();
            get_g(s,0);
            int tot=1;
            for(int i=1; i <= n; i++){
                if(i==t)continue;
                tot+=cmp(i,t)==3;
            }
            if(tot<=r)pr("1\n");else pr("0\n");
        }
    //     return 0;
    // }
    return 0;
}