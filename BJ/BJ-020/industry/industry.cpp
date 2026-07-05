#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<int,ll> pil;
typedef pair<ll,int> pli;
typedef pair<ll,ll> pll;
template<typename T>
void chkmin(T &x,const T &y){x=min(x,y);}
template<typename T>
void chkmax(T &x,const T &y){x=max(x,y);}
const int inf=0x3f3f3f3f;
const ll infll=0x3f3f3f3f3f3f3f3f;
const int N=100005,SN=15;
int n,m,fa[N][25],dep[N];
vector<int> G[N];
void dfs(int u,int f){
    fa[u][0]=f,dep[u]=dep[f]+1;
    for(auto v:G[u]){
        if(v==f) continue;
        dfs(v,u);
    }
}
int lca(int u,int v){
    if(dep[u]>dep[v]) swap(u,v);
    for(int i=20;i>=0;i--) if(dep[fa[v][i]]>=dep[u]) v=fa[v][i];
    if(u==v) return u;
    for(int i=20;i>=0;i--) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
int dis(int u,int v){
    return dep[u]+dep[v]-2*dep[lca(u,v)];
}
int tot=0,deg[N],vis[N],rk[N];
multiset<int,greater<int>> a[N];
struct Cmp{
    bool operator()(int x,int y)const{
        for(auto it1=a[x].begin(),it2=a[y].begin();it1!=a[x].end()&&it2!=a[y].end();it1++,it2++){
            if(*it1<*it2) return 0;
            if(*it1>*it2) return 1;
        }
        return a[x].size()>a[y].size();
    }
};
template<typename T>
bool equal(const T &x,const T &y){
    if(x.size()!=y.size()) return false;
    for(auto it1=x.begin(),it2=y.begin();it1!=x.end()&&it2!=y.end();it1++,it2++) if(*it1!=*it2) return false;
    return true;
}
void merge(vector<int> &a,const vector<int> &b){
    int i=0,j=0;
    vector<int> c;
    while(i<a.size()||j<b.size()){
        if(j>=b.size()||(i<a.size()&&a[i]>b[j])) c.push_back(a[i++]);
        else c.push_back(b[j++]);
    }
    a.swap(c);
}
void build(int x){
    tot=0;
    priority_queue<int,vector<int>,Cmp> pq;
    for(int i=1;i<=n;i++){
        if(i!=x&&G[i].size()==1) pq.push(i);
        deg[i]=G[i].size(),vis[i]=0,a[i].clear(),rk[i]=0;
        if(i!=x) deg[i]--;
    }
    int lst=0;
    while(pq.size()){
        int u=pq.top();
        pq.pop();
        if(!lst||!equal(a[lst],a[u])) tot++;
        rk[u]=tot,lst=u;
        vis[u]=1;
        if(u!=x){
            int f;
            for(auto v:G[u]) if(!vis[v]){
                f=v;
                break;
            }
            a[f].insert(rk[u]);
            if(!(--deg[f])) pq.push(f);
        }
    }
    // for(int i=1;i<=n;i++) printf("%d ",rk[i]);printf("\n");
}
int main(){
    #ifndef JZQ
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    #endif
    scanf("%*d%d",&n);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        G[u].push_back(v),G[v].push_back(u);
    }
    dfs(1,1);
    for(int i=1;i<=20;i++) for(int j=1;j<=n;j++) fa[j][i]=fa[fa[j][i-1]][i-1];
    int flag=0;
    for(int i=1;i<=n;i++) if(G[i].size()==n-1){
        flag=i;
        break;
    }
    scanf("%d",&m);
    for(int i=1;i<=m;i++){
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(r==1){
            int ans=0;
            if(s!=t){
                if(ox&&oy) ans=dis(s,t)+1;
                else if(ox||oy) ans=1;
                else ans=0;
            }
            else ans=1;
            printf("%d\n",ans);
            continue;
        }
        if(flag){
            vector<int> X,Y,ch;
            if(ox||oy){
                int l=lca(s,t);
                for(int p=s;p!=l;p=fa[p][0]) ch.push_back(p);
                for(int p=t;p!=l;p=fa[p][0]) ch.push_back(p);
                ch.push_back(l);
            }
            if(ox) X=ch;
            else X={s};
            if(oy) Y=ch;
            else Y={t};
            int ans=0;
            for(auto x:X){
                for(auto y:Y){
                    if(x==y) ans++;
                    else if(x!=flag){
                        if(y==flag) ans+=(r>=2);
                        else ans+=(r>=3);
                    }
                    else ans+=(r>=2);
                }
            }
            printf("%d\n",ans);
            continue;
        }
        build(s);
        int cnt=1;
        for(int i=1;i<=n;i++) if(rk[i]>rk[t]) cnt++;
        if(cnt<=r) printf("1\n");
        else printf("0\n");
    }
    return 0;
}