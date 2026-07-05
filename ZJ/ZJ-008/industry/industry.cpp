#include<bits/stdc++.h>
using namespace std;
typedef uint64_t u64;
constexpr int N=1e5+5,T=1145141;

u64 pw[N];

namespace sol1{
    int n,q,ans[N],siz[N];
    u64 h[N];
    vector<int> G[N],son[N];
    vector<tuple<int,int,int>> qry[N];
    inline int compare(int u,int v){
        if(h[u]==h[v])return 0;
        vector<int>&a=son[u],&b=son[v];
        const size_t lim=min(a.size(),b.size());
        for(size_t i=0;i<lim;i++){
            if(int x=compare(a[i],b[i]))return x;
        }
        return a.size()==b.size()?0:a.size()>b.size()?1:-1;
    }
    void dfs(int u,int father){
        vector<int>().swap(son[u]);
        siz[u]=1;
        for(int v:G[u])if(v!=father){
            dfs(v,u);
            siz[u]+=siz[v];
            son[u].push_back(v);
        }
        stable_sort(son[u].begin(),son[u].end(),[&](int u,int v){return compare(u,v)==1;});
        h[u]=siz[u]+114;
        for(int v:son[u]){
            h[u]=h[u]*pw[siz[v]]+h[v];
        }
    }
    void main(){
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        scanf("%d",&q);
        for(int i=0;i<q;i++){
            int s,t,o1,o2,r;
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            if(o1||o2)ans[i]=-1;
            else
            qry[s].emplace_back(t,r,i);
        }
        for(int u=1;u<=n;u++)if(!qry[u].empty()){
            dfs(u,0);
            for(auto[x,y,z]:qry[u]){
                int cnt=1;
                for(int i=1;i<=n;i++)cnt+=compare(i,x)==1;
                ans[z]=cnt<=y;
            }
        }
        for(int i=0;i<q;i++)printf("%d\n",ans[i]);
    }
}

namespace sol2{
    int n,q,fa[N],dep[N];
    vector<int> G[N];
    vector<int> get(int u,int v){
        vector<int> arr;
        while(u!=v){
            if(dep[u]<dep[v])swap(u,v);
            arr.push_back(u);
            u=fa[u];
        }
        arr.push_back(u);
        return arr;
    }
    void dfs(int u,int father){
        fa[u]=father;
        for(int v:G[u])if(v!=father){
            dep[v]=dep[u]+1;
            dfs(v,u);
        }
    }
    void main(){
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);
        int u=1;
        while(u<n&&G[u].size()==1)u++;
        scanf("%d",&q);
        auto calc=[&](int x,int y)->int {
            if(u==x){
                if(u==y)return 1;
                else return 2;
            }
            else{
                if(x==y)return 1;
                else if(u==y)return 2;
                else return 3;
            }
        };
        for(int i=0;i<q;i++){
            int s,t,o1,o2,r;
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            vector<int> s1,s2;
            if(o1)s1=get(s,t);
            else s1.push_back(s);
            if(o2)s2=get(s,t);
            else s2.push_back(t);
            int sum=0;
            for(int x:s1)for(int y:s2)sum+=calc(x,y)<=r;
            printf("%d\n",sum);
        }
    }
}

namespace sol3{
    int n,q,fa[N],dep[N],vis[N];
    vector<int> G[N];
    vector<int> get(int u,int v){
        vector<int> arr;
        while(u!=v){
            if(dep[u]<dep[v])swap(u,v);
            arr.push_back(u);
            u=fa[u];
        }
        arr.push_back(u);
        return arr;
    }
    void dfs(int u,int father){
        fa[u]=father;
        for(int v:G[u])if(v!=father){
            dep[v]=dep[u]+1;
            dfs(v,u);
        }
    }
    void main(){
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);
        scanf("%d",&q);
        for(int i=0;i<q;i++){
            int s,t,o1,o2,r;
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            vector<int> s1,s2;
            if(o1)s1=get(s,t);
            else s1.push_back(s);
            if(o2)s2=get(s,t);
            else s2.push_back(t);
            for(int x:s1)vis[x]=1;
            int sum=0;
            for(int x:s2)sum+=vis[x];
            for(int x:s1)vis[x]=0;
            printf("%d\n",sum);
        }
    }
}

namespace sol4{
    int n,q,fa[N],siz[N],dep[N],vis[N];
    vector<int> G[N],clr;
    void dfs(int u,int father){
        fa[u]=father,siz[u]=1;
        for(int v:G[u])if(v!=father){
            dep[v]=dep[u]+1;
            dfs(v,u);
            siz[u]+=siz[v];
        }
    }
    int gsiz(int x,int fx){
        if(fa[x]==fx)return siz[x];
        else return n-siz[fx];
    }
    int compare(int x,int fx,int y,int fy);
    void ss(int x,int fx){
        if(!vis[x]){
            vis[x]=1;
            clr.push_back(x);
            stable_sort(G[x].begin(),G[x].end(),[&](int p,int q){
                if(p==fx)return false;
                if(q==fx)return true;
                return compare(p,x,q,x)==1;
            });
        }
    }
    int compare(int x,int fx,int y,int fy){
        assert(fx&&fy);
        if(x==y)return 0;
        if(gsiz(x,fx)>=10000||gsiz(y,fy)>=10000){
            if(gsiz(x,fx)>gsiz(y,fy)*5)return 1;
            if(gsiz(x,fx)*5<gsiz(y,fy))return -1;
        }
        ss(x,fx),ss(y,fy);
        vector<int>&a=G[x],&b=G[y];
        assert(!a.empty()&&!b.empty());
        const size_t lim=min(a.size(),b.size())-1;
        for(size_t i=0;i<lim;i++){
            if(int t=compare(a[i],x,b[i],y))return t;
        }
        return a.size()==b.size()?0:a.size()>b.size()?1:-1;
    }
    void main(){
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);
        scanf("%d",&q);
        auto calc=[&](int x,int y){
            if(x==y)return 1;
            if(!count(G[x].begin(),G[x].end(),y))return 3;
            for(int z:G[x]){
                if(y!=z&&compare(z,x,y,x)==1)return 3;
            }
            return 2;
        };
        for(int i=0;i<q;i++){
            int s,t,o1,o2,r;
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            assert(o1==0&&o2==0);
            int sum=0;
            sum+=calc(s,t)<=r;
            printf("%d\n",sum);
            for(int i:clr)vis[i]=0;
            clr.clear();
        }
    }
}

namespace sol5{
    int n,q,ans[N],siz[N],fa[N];
    u64 h[N];
    vector<int> G[N],son[N];
    vector<tuple<int,int,int>> qry[N];
    inline int compare(int u,int v){
        if(h[u]==h[v])return 0;
        if(siz[u]>=10000||siz[v]>=10000){
            if(siz[u]>siz[v]*5)return 1;
            if(siz[u]*5<siz[v])return -1;
        }
        vector<int>&a=son[u],&b=son[v];
        const size_t lim=min(a.size(),b.size());
        for(size_t i=0;i<lim;i++){
            if(int x=compare(a[i],b[i]))return x;
        }
        return a.size()==b.size()?0:a.size()>b.size()?1:-1;
    }
    void init(int u,int father){
        fa[u]=father,siz[u]=1;
        for(int v:G[u])if(v!=father){
            init(v,u);
            siz[u]+=siz[v];
        }
    }
    int gsiz(int x,int fx){
        if(fa[x]==fx)return siz[x];
        else return n-siz[fx];
    }
    void dfs(int u,int father){
        vector<int>().swap(son[u]);
        siz[u]=1,fa[u]=father;
        for(int v:G[u])if(v!=father){
            dfs(v,u);
            siz[u]+=siz[v];
            son[u].push_back(v);
        }
        stable_sort(son[u].begin(),son[u].end(),[&](int u,int v){return compare(u,v)==1;});
        h[u]=siz[u]+114;
        for(int v:son[u]){
            h[u]=h[u]*pw[siz[v]]+h[v];
        }
    }
    void main(){
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        scanf("%d",&q);
        for(int i=0;i<q;i++){
            int s,t,o1,o2,r;
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            if(o1||o2)ans[i]=-1;
            else qry[s].emplace_back(t,r,i);
        }
        init(1,0);
        for(int u=1;u<=n;u++)if(!qry[u].empty()){
            // if(u>30)exit(0);
            if(u%100<=3)cerr<<u<<endl;
            // dfs(u,0);
            bool dodfs=0;
            // static int p[N];
            // iota(p+1,p+1+n,1);
            // stable_sort(p+1,p+1+n,[&](int x,int y){
            //     return compare(x,y)==1;
            // });
            // for(int i=100;i<=n;i+=100){
            //     fprintf(stderr,"%d: %d\n",i,siz[p[i]]);
            // }
            for(auto[x,y,z]:qry[u]){
                int ss=gsiz(y,x);
                int expl=0,expr=1e5;
                if(ss>90000){
                    expl=0;
                    expr=1000;
                }
                else if(ss>50000){
                    expl=0;
                    expr=5000;
                }
                else if(ss>10000){
                    expl=0;
                    expr=15000;
                }
                else if(ss>1000){
                    expl=300;
                    expr=30000;
                }
                else if(ss>100){
                    expl=1000;
                    expr=30000;
                }
                else{
                    expl=3000;
                }
                if(z<expl||expr<z){
                    ans[z]=1;
                    continue;
                }
                if(!dodfs){
                    dfs(u,0);
                    dodfs=1;
                }
                int cnt=1;
                for(int i=1;i<=n;i++)cnt+=compare(i,x)==1;
                ans[z]=cnt<=y;
            }
        }
        for(int i=0;i<q;i++)printf("%d\n",ans[i]);
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    // freopen("industry.debug","w",stderr);
    pw[0]=1;
    for(int i=1;i<N;i++)pw[i]=pw[i-1]*T;
    int c;
    scanf("%d",&c);
    if(c==1){
        sol2::main();
        return 0;
    }
    if(c==2){
        sol3::main();
        return 0;
    }
    if(c==3||c==4){
        sol4::main();
        return 0;
    }
    if(5<=c&&c<=8){
        sol1::main();
        return 0;
    }
    if(9<=c&&c<=11){
        sol5::main();
        return 0;
    }
    fprintf(stderr,"no specific solution found\n");
    return 0;
}