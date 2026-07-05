#include<bits/stdc++.h>
#define ll long long
using namespace std;
int Case;
int n,q,m;
const int N=1e5+5;
vector<int> G[N];
namespace P4{
    int Fa[N];
    int f[3][N],Rt;
    void dfs(int u,int fa=0){
        Fa[u]=fa;
        for(auto v:G[u]){
            if(v==fa)continue;
            dfs(v,u);
        }
        return;
    }
    void init(int rt){
        Rt=rt;
        for(int u=1;u<=n;u++){
            f[1][u]=(u!=rt? 2:1);
            f[0][u]=(u!=rt? 3:2);
            f[2][u]=1;
        }
        return;
    }
    vector<int> get(int u,int v){
        if(u==v)return {u};
        vector<int> res;
        res.push_back(Rt);
        if(u!=Rt)res.push_back(u);
        if(v!=Rt)res.push_back(v);
        return res;
    }
}
namespace P8{
    int Fa[N][20],dep[N];
    void dfs(int u,int fa){
        Fa[u][0]=fa;
        dep[u]=dep[fa]+1;
        for(auto v:G[u]){
            if(v==fa)continue;
            dfs(v,u);
        }
    }
    void init(){
        for(int i=1;i<=18;i++){
            for(int u=1;u<=n;u++){
                Fa[u][i]=Fa[Fa[u][i-1]][i-1];
            }
        }
    }
    int count(int x,int y){
        int sum=dep[x]+dep[y];
        if(dep[x]<dep[y])swap(x,y);
        for(int i=18;i>=0;i--){
            if(dep[Fa[x][i]]>=dep[y])x=Fa[x][i];
        }
        // cerr<<dep[x]<<' '<<dep[y]<<endl;
        // exit(0);
        if(x==y)return sum-dep[x]-dep[Fa[x][0]];
        for(int i=18;i>=0;i--){
            if(Fa[x][i]!=Fa[y][i])x=Fa[x][i],y=Fa[y][i];
        }
        // cerr<<x<<' '<<y<<endl;
        x=Fa[x][0];
        // cerr<<x<<' '<<y<<endl;
        // exit(0);
        return sum-dep[x]-dep[Fa[x][0]];
    }
}
namespace P24{
    int f[2005][2005],Rt;
    int dis[N],id[N];
    bool cmp(int x,int y){
        int len=min((int)G[x].size(),(int)G[y].size());
        for(int i=0;i<(int)len;i++){
            if(f[Rt][G[x][i]]!=f[Rt][G[y][i]])return f[Rt][G[x][i]]<f[Rt][G[y][i]];
        }
        return (int)G[x].size()<G[y].size();
    }
    void dfs(int u,int fa){
        dis[u]=1;
        for(auto v:G[u]){
            if(v==fa)continue;
            dfs(v,u);
            dis[u]=max(dis[u],dis[v]+1);
        }
        return;
    }
    void solve(int rt){
        Rt=rt;
        dfs(rt,0);
        for(int u=1;u<=n;u++)id[u]=u;
        sort(id+1,id+n+1,[&](int x,int y){
            return dis[x]<dis[y];
        });
        int tot=1,i;
        for(i=1;dis[id[i]]==1;i++){
            f[rt][id[i]]=1;
        }
        int lst=i;
        for(;i<=n;i++){
            sort(G[id[i]].begin(),G[id[i]].end(),[&](int x,int y){
                return f[rt][x]>f[rt][y];
            });
            if(dis[id[i]]!=dis[id[i+1]]){
                sort(id+lst,id+i+1,cmp);
                ++tot;
                f[rt][id[lst]]=tot;
                for(int p=lst+1;p<=i;p++){
                    if(cmp(id[p-1],id[p]))++tot;
                    f[rt][id[p]]=tot;
                }
                lst=i+1;
            }
        }
        for(int i=1;i<=n;i++)f[rt][i]=n-f[rt][i]+1;
        vector<int> lisan;
        for(int i=1;i<=n;i++)lisan.push_back(f[rt][i]);
        sort(lisan.begin(),lisan.end());
        lisan.resize(unique(lisan.begin(),lisan.end())-lisan.begin());
        for(int i=1;i<=n;i++)f[rt][i]=lower_bound(lisan.begin(),lisan.end(),f[rt][i])-lisan.begin()+1;
        return;
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&Case);
    scanf("%d",&n);
    for(int i=1,u,v;i<n;i++){
        scanf("%d %d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    scanf("%d",&m);
    if(Case==1){
        int rt;
        for(int i=1;i<=n;i++){
            if((int)G[i].size()==n-1){
                rt=i;
            }
        }
        P4::init(rt);
        P4::dfs(rt,0);
        int q=0;
        while(m--){
            int s,t,ox,oy,r;
            scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
            vector<int> X,Y;
            if(ox)X=P4::get(s,t);
            else X=P4::get(s,s);
            if(oy)Y=P4::get(s,t);
            else Y=P4::get(t,t);
            int ans=0;
            ++q;
            for(auto x:X){
                for(auto y:Y){
                    ans+=(P4::f[(x==rt? 1:x==y? 2:0)][y]<=r);
                }
            }
            printf("%d\n",ans);
        }
    }
    else if(Case==2){
        P8::dfs(1,0);
        P8::init();
        while(m--){
            int s,t,ox,oy,r;
            scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
            vector<int> X,Y;
            int ans=0;
            if(ox&&oy){
                ans+=P8::count(s,t);
            }
            else if(ox||oy){
                ans=1;
            }
            else{
                ans=(s==t);
            }
            printf("%d\n",ans);
        }
    }
    else if(Case<=8){
        for(int i=1;i<=n;i++){
            P24::solve(i);
        }
        // for(int i=1;i<=n;i++){
        //     for(int j=1;j<=n;j++){
        //         cerr<<P24::f[i][j]<<' ';
        //     }
        //     cerr<<endl;
        // }
        while(m--){
            int s,t,ox,oy,r;
            scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
            printf("%d\n",P24::f[s][t]<=r? 1:0);
        }
    }
    return 0;
}
//g++ -std=c++14 -O2 -o a industry.cpp