// task 1,2 5,6.

/*
Goodbye...

Wish...
*/
#include<bits/stdc++.h>
#define all(X) X.begin(),X.end()
using namespace std;

const int N=1e5+10;
int SID,n,m;
vector<int> e[N];

namespace task2{
    int fa[N],dep[N],vis[N]; // random gen.
    void dfs(int u,int fr){
        dep[u]=dep[fr]+1,fa[u]=fr;
        for(int v:e[u]) if(v!=fr)
            dfs(v,u);
    }
    void init(){
        dfs(1,0);
    }
    int getdist(int u,int v){
        int rt=v;
        for(int i=u;i;i=fa[i])  vis[i]=true;
        for(int i=v;i;i=fa[i]) if(vis[i]){ rt=i; break; }
        for(int i=u;i;i=fa[i])  vis[i]=false;
        return dep[u]+dep[v]-2*dep[rt]+1;
    }
    void query(int u,int v,int ox,int oy,int r){
        if(ox && oy){
            printf("%d\n",getdist(u,v));
        }else if(ox || oy)
            printf("%d\n",1);
        else
            printf("%d\n",u==v);
    }
}
namespace task1{
    int Rt=0;
    void init(){
        for(int i=1;i<=n;i++)
            if((int)e[i].size() == n-1) Rt=i;
    }
    void flower(int u,int v,int ox,int oy,int r){
        if(u==v) return printf("1\n"),void();
        if(v==Rt) swap(u,v);
        if(ox && oy){
            if(u==Rt){
                printf("%d\n", 2 + (r>=2)*2 );
            }else{
                printf("%d\n", 3 + (r>=2)*4 + (r>=3)*2);
            }
        }else if(ox || oy){
            if(ox){
                if(u==Rt) printf("%d\n",1+(r>=2));
                else printf("%d\n",1+(r>=2)+(r>=3));
            }else{
                if(u==Rt) printf("%d\n",1+(r>=2));
                else printf("%d\n",1+(r>=2)+(r>=3));
            }
        }else{
            if(r==1) printf("%d\n",u==v);
            else if(r==2) printf("%d\n",u==Rt);
            else printf("1\n");
        }
    }
}
namespace brute{
    typedef vector<int> VI;
    typedef pair<VI,int> pnt;
    int fa[N],deg[N],f[N];
    VI sq[N];
    void dfs(int u,int fr){
        fa[u]=fr,deg[u]=0;
        for(int v:e[u]) if(v!=fr)
            dfs(v,u),++deg[u];
    }
    void query(int s,int t,int r){
        // cerr<<"query: "<<s<<" "<<t<<" "<<r<<endl;
        for(int i=1;i<=n;i++)
            sq[i].clear(),f[i]=0;
        dfs(s,0);
        priority_queue<pnt,vector<pnt>,greater<pnt> > q;
        for(int i=1;i<=n;i++)
            if(!deg[i]) q.emplace((VI){},i);
        
        map<VI,int> tab;
        int idx=0;
        while(!q.empty()){
            auto [seq,u]=q.top(); q.pop();
            if(tab.find(seq)!=tab.end()) f[u]=tab[seq];
            else    f[u]=tab[seq]=++idx;
            // if(u==t) return printf("%d\n",f[t]<=r),void();
            for(int i=u;i;i=fa[i]) sq[i].push_back(f[u]);
            int fu=fa[u];
            if(fu && !--deg[fu])
                sort(all(sq[fu]),greater<int>()),q.emplace(sq[fu],fu);
        }
        printf("%d\n",idx-f[t]+1<=r);
        return ;
    }
}
int main(){
    freopen("industry.in","r",stdin);
    // freopen("./industry/industry12.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&SID,&n);
    for(int i=1,u,v;i<n;i++)
        scanf("%d%d",&u,&v),e[u].push_back(v),e[v].push_back(u);
    scanf("%d",&m);
    if(SID==1) task1::init();
    if(SID==2) task2::init();

    for(int i=1,s,t,ox,oy,r;i<=m;i++){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(SID==1){
            task1::flower(s,t,ox,oy,r);
        }else if(SID==2){
            task2::query(s,t,ox,oy,r);
        }else if(5<=SID && SID<=8)
            brute::query(s,t,r);        
    }
    return 0;
}
