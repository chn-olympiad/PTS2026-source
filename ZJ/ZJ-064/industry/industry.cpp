#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<int> vi;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
const int N=1e5+5;
const int M=2005;
const int inf=1e9+7;
namespace SOL1{
    int n,m,mid;
    vector<int> g[N];
    inline int f(int x,int y){
        if(x==y) return 1;
        if(y==mid) return 2;
        return 3-(x==mid?1:0);
    }
    void sol(){
        scanf("%d",&n);
        int u,v;
        for(int i=1;i<n;i++){
            scanf("%d%d",&u,&v);
            g[u].eb(v),g[v].eb(u);
        }
        for(int i=1;i<=n;i++) if((int)g[i].size()==n-1) mid=i;
        int s,t,o1,o2,r;
        scanf("%d",&m);
        for(int i=1;i<=m;i++){
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            vi g1,g2;
            g1.eb(s),g2.eb(t);
            if(o1){
                if(s!=t) g1.eb(t);
                if(s!=mid&&t!=mid&&s!=t) g1.eb(mid);
            }
            if(o2){
                if(s!=t) g2.eb(s);
                if(s!=mid&&t!=mid&&s!=t) g2.eb(mid);
            }
            int res=0;
            for(int x:g1) for(int y:g2) if(f(x,y)<=r) res++;
            printf("%d\n",res);
        }
    }
};
namespace SOL2{
    int n,m,dep[N],fa[N];
    vector<int> g[N];
    inline int f(int x,int y){
        if(x==y) return 1;
        return 2;
    }
    void dfs(int u,int fat){
        fa[u]=fat,dep[u]=dep[fat]+1;
        for(int v:g[u]){
            if(v==fat) continue;
            dfs(v,u);
        }
    }
    vi path(int u,int v){
        vi g;
        while(u!=v){
            if(dep[u]<dep[v]) swap(u,v);
            g.eb(u),u=fa[u];
        }
        g.eb(u);
        return g;
    }
    bool bj[N];
    void sol(){
        scanf("%d",&n);
        int u,v;
        for(int i=1;i<n;i++){
            scanf("%d%d",&u,&v);
            g[u].eb(v),g[v].eb(u);
        }
        dfs(1,0);
        int s,t,o1,o2,r;
        scanf("%d",&m);
        for(int i=1;i<=m;i++){
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            vi g1,g2;
            g1.eb(s),g2.eb(t);
            if(o1) g1=path(s,t);
            if(o2) g2=path(s,t);
            int res=0;
            for(int x:g1) bj[x]=1;
            for(int x:g2) res+=bj[x];
            for(int x:g1) bj[x]=0;
            printf("%d\n",res);
        }
    }
};
int tid,n,m,f[M][M];
string s[M];
vector<int> g[N];
void dfs(int u,int fa){
    s[u]="";
    vector<string> vec;
    for(int v:g[u]){
        if(v==fa) continue;
        dfs(v,u),vec.pb(s[v]);
    }
    sort(vec.begin(),vec.end());
    reverse(vec.begin(),vec.end());
    s[u]+='2';
    for(string it:vec) s[u]+=it+'0';
    s[u]+='1';
}
vector<pair<string,int> > vec;
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&tid);
    if(tid==1){
        SOL1::sol();
        return 0;
    }
    if(tid==2){
        SOL2::sol();
        return 0;
    }
    scanf("%d",&n);
    int u,v;
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        g[u].eb(v),g[v].eb(u);
    }
    for(int i=1;i<=n;i++){
        dfs(i,0);
        vec.clear();
        for(int j=1;j<=n;j++) vec.pb({s[j],j});
        sort(vec.begin(),vec.end());
        for(int j=0,k=0;j<n;j++){
            while(k<n&&vec[k].fi<=vec[j].fi) k++;
            f[i][vec[j].se]=n-k+1; 
        }
        //for(int j=1;j<=n;j++) printf("f:%d %d %d\n",i,j,f[i][j]);
    }
    int s,t,o1,o2,r;
    scanf("%d",&m);
    for(int i=1;i<=m;i++){
        scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
        if(f[s][t]<=r) puts("1");
        else puts("0");
    }
    return 0;
}