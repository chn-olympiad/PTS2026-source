#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int sid,n,m,dep[N],fa[N];
vector<int> G[N];
void DFS1(int u,int fu){
    fa[u]=fu;
    for(int v:G[u]){
        if(v==fu) continue;
        dep[v]=dep[u]+1,DFS1(v,u);
    }
}
vector<int> Path(int u,int v){
    vector<int> res;
    while(u!=v){
        if(dep[u]<dep[v]) swap(u,v);
        res.push_back(u),u=fa[u];
    }
    res.push_back(u);
    return res;
}
namespace SubA{
    int root;
    int Rank(int x,int y){
        if(x==y) return 1;
        if(x==root) return 2;
        if(y==root) return 2;
        return 3;
    }
    void Main(){
        for(root=1;root<=n;++root){
            if(G[root].size()==n-1) break;
        }
        cin>>m;
        for(int i=1;i<=m;++i){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            vector<int> X(ox?Path(s,t):vector<int>{s}),Y(oy?Path(s,t):vector<int>{t});
            int ans=0;
            for(int x:X){
                for(int y:Y){
                    ans+=(Rank(x,y)<=r);
                }
            }
            printf("%d\n",ans);
        }
    }
}
namespace SubR1{
    void Main(){
        cin>>m;
        for(int i=1;i<=m;++i){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0) printf("%d\n",s==t);
            if(ox==0&&oy==1) puts("1");
            if(ox==1&&oy==0) puts("1");
            if(ox==1&&oy==1) printf("%ld\n",Path(s,t).size());
        }
    }
}
namespace BF{
    vector<tuple<int,int,int>> que[N];
    int ans[N],rank[N];
    vector<int> val[N];
    int ds[N],pds;
    bool Cmpval(const vector<int>& u,const vector<int>& v){
        int lim=min(u.size(),v.size());
        for(int i=0;i<lim;++i){
            if(rank[u[i]]<rank[v[i]]) return 1;
            if(rank[u[i]]>rank[v[i]]) return 0;
        }
        return u.size()<v.size();
    }
    bool Equal(const vector<int>& u,const vector<int>& v){
        if(u.size()!=v.size()) return 0;
        for(int i=0;i<u.size();++i) if(rank[u[i]]!=rank[v[i]]) return 0;
        return 1;
    }
    void Insert(int p){
        int i;
        for(i=pds;i>=0;--i){
            if(i&&!Cmpval(val[ds[i]],val[p])) ++rank[ds[i+1]=ds[i]];
            else{
                rank[ds[i+1]=p]=(i+1<=pds&&Equal(val[p],val[ds[i+2]])?rank[ds[i+2]]:i+1);
                break;
            }
        }
        ++pds;
        // if(pds>=i+2) assert(!Equal(val[p],val[ds[i+2]]));
    }
    void Erase(int p){
        int i;
        for(i=pds;i;--i) if(ds[i]==p) break;
        // if(ds[i]!=p) fprintf(stderr,"%d %d %d\n",i,ds[i],p);
        // assert(ds[i]==p);
        // int dlt=((i==1||!Equal(val[ds[i]],val[ds[i-1]]))&&(i==pds||!Equal(val[ds[i]],val[ds[i+1]])));
        for(int j=i-1;j&&Equal(val[p],val[ds[j]]);--j) --rank[ds[j]];
        for(;i<pds;++i) --rank[ds[i]=ds[i+1]];
        --pds;
    }
    bool Cmprank(int u,int v){ return rank[u]==rank[v]?u<v:rank[u]>rank[v]; }
    void DFS2(int u,int fu){
        for(int v:G[u]){
            if(v==fu) continue;
            DFS2(v,u);
            val[u].emplace_back(v);
        }
        sort(val[u].begin(),val[u].end(),Cmprank);
        Insert(u);
        // printf("DFS2: %d %d\n",u,fu);
        // for(int i=1;i<=pds;++i) printf("%d%c",ds[i]," \n"[i==pds]);
        // for(int i=1;i<=n;++i) printf("%d%c",rank[i]," \n"[i==n]);
    }
    void DFS3(int u,int fu){
        assert(val[u].size()==G[u].size());
        for(auto [v,lim,id]:que[u]) ans[id]+=(rank[ds[pds]]-rank[v]+1<=lim);
        Erase(u);
        assert(pds==n-1);
        for(int v:G[u]){
            if(v==fu) continue;
            val[u].erase(lower_bound(val[u].begin(),val[u].end(),v,Cmprank));
            Erase(v),Insert(u);
            val[v].insert(lower_bound(val[v].begin(),val[v].end(),u,Cmprank),u);
            Insert(v);
            DFS3(v,u);
            Erase(v);
            val[v].erase(lower_bound(val[v].begin(),val[v].end(),u,Cmprank));
            Erase(u),Insert(v);
            val[u].insert(lower_bound(val[u].begin(),val[u].end(),v,Cmprank),v);
        }
        Insert(u);
    }
    void Main(){
        cin>>m;
        for(int i=1;i<=m;++i){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            vector<int> X(ox?Path(s,t):vector<int>{s}),Y(oy?Path(s,t):vector<int>{t});
            int ans=0;
            for(int x:X)
                for(int y:Y) que[x].emplace_back(y,r,i);
        }
        DFS2(1,0);
        // assert(pds==n);
        // for(int i=1;i<=n;++i) printf("%d%c",ds[i]," \n"[i==n]);
        // for(int i=1;i<=n;++i) printf("%d%c",rank[i]," \n"[i==n]);
        DFS3(1,0);
        for(int i=1;i<=m;++i) printf("%d\n",ans[i]);
    }
}
void Work(){
    cin>>sid>>n;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    DFS1(1,0);
    if(sid==1){
        SubA::Main();
        return ;
    }
    if(sid==2){
        SubR1::Main();
        return ;
    }
    BF::Main();
}
int main(){
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    Work();
    fclose(stdin),fclose(stdout);
    return 0;
}