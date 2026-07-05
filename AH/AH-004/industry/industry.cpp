#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define eb emplace_back
typedef long long ll;
typedef pair<int,int> pii;
template<class T>
void in(T &x){
    x=0; char c=getchar(); int f=1;
    while(c<'0'||c>'9'){
        if(c=='-') f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        x=x*10+c-'0';
        c=getchar();
    }
    x*=f;
}
const int N=100010;
int c,n,u,v,m,s,t,ox,oy,r;
vector<int> h[N],g[N];
int fa[N],dep[N],dep2[N];
vector<int> info[N];
int rk[N<<1],cnt;
void dfs(int u,int f){
    if(f) g[f].push_back(u);
    fa[u]=f;
    for(int v:h[u]){
        if(v==f) continue;
        dfs(v,u);
        dep[u]=max(dep[u],dep[v]);
    }
    dep[u]++;
    if(u!=1) info[dep[u]].push_back(u);
}
void dfs2(int u){
    if(u!=1) info[dep2[u]].push_back(u+n);
    for(int v:g[u]){
        int mx=dep2[u];
        for(int w:g[u])
            if(w!=v) mx=max(mx,dep[w]);
        dep2[v]=mx+1;
        dfs2(v);
    }
}
vector<int> lis[N<<1];
int hi[N];
bool cmp(int x,int y){
    int l=min(lis[x].size(),lis[y].size());
    for(int i=0;i<l;i++)
        if(lis[x][i]>lis[y][i]) return 0;
        else if(lis[x][i]<lis[y][i]) return 1;
    return lis[x].size()<lis[y].size();
}
bool eq(int x,int y){
    if(lis[x].size()!=lis[y].size()) return 0;
    for(int i=0;i<lis[x].size();i++)
        if(lis[x][i]!=lis[y][i]) return 0;
    return 1;
}
struct Query{
    int u,r,id;
};
struct BIT{
    int a[N<<1];
    int lowbit(int x){return x&-x;}
    void update(int x,int y){
        for(;x<=(n<<1);x+=lowbit(x))
            a[x]+=y;
    }
    int query(int x){
        int ans=0;
        for(;x;x-=lowbit(x)) ans+=a[x];
        return ans;
    }
}bit;
vector<Query> q[N];
int anc[N];
int ans[N];
void calc(int u){
    for(Query x:q[u]){
        // printf("%d %d %d\n",x.id,x.u,anc[x.u]?rk[anc[x.u]+n]:rk[x.u]);
        ans[x.id]=(bit.query(n<<1)-bit.query(anc[x.u]?rk[anc[x.u]+n]:rk[x.u]))<=x.r-1;
    }
    for(int v:g[u]){
        bit.update(rk[v],-1);
        bit.update(rk[v+n],1);
        anc[u]=v;
        calc(v);
        bit.update(rk[v],1);
        bit.update(rk[v+n],-1);
    }
    anc[u]=0;
}
void sub1(){
    in(n);
    for(int i=1;i<n;i++){
        in(u); in(v);
        h[u].push_back(v);
        h[v].push_back(u);
    }
    dfs(1,0); dfs2(1);
    for(int i:info[1]) rk[i]=1; cnt=1;
    for(int i=2;i<=n;i++){
        if(info[i].empty()) continue;
        for(int j:info[i]){
            // printf("%d ",j);
            if(j>n){
                // printf("%d %d %d\n",i,j,fa[fa[j-n]]);
                for(int x:g[fa[j-n]])
                    if(x!=j-n) lis[j].push_back(rk[x]);
                if(fa[fa[j-n]]) lis[j].push_back(rk[fa[j-n]+n]);
            }else{
                for(int x:g[j])
                    lis[j].push_back(rk[x]);
            }
            sort(lis[j].begin(),lis[j].end(),greater<int>()); 
        }
        // putchar('\n');
        sort(info[i].begin(),info[i].end(),cmp);
        rk[info[i][0]]=++cnt;
        for(int j=1;j<info[i].size();j++){
            if(!eq(info[i][j-1],info[i][j])) cnt++;
            rk[info[i][j]]=cnt;
        }
    }
    in(m);
    for(int i=1;i<=m;i++){
        in(s); in(t); in(ox); in(oy); in(r);
        if(s==t) ans[i]=1;
        else q[s].push_back((Query){t,r-1,i});
    }
    for(int i=2;i<=n;i++) bit.update(rk[i],1);
    calc(1);
    for(int i=1;i<=m;i++) printf("%d\n",ans[i]);
}
void sub2(){
    
}
int du[N];
int calc(int x,int y,int mx,int r){
    if(x==y) return 1;
    if(x==mx||y==mx) return r>=2;
    return r>=3;
}
void sub3(){
    in(n);
    for(int i=1;i<n;i++){
        in(u); in(v);
        du[u]++;
        du[v]++;
    }
    int mx=0;
    for(int i=1;i<=n;i++)
        if(du[i]>du[mx]) mx=i;
    in(m); int x,y;
    while(m--){
        in(x); in(y); in(ox); in(oy); in(r);
        int ans=0;
        if(x==y) ans=calc(x,y,mx,r);
        else if(x==mx||y==mx){
            ans=calc(x,y,mx,r);
            if(ox) ans++;
            if(oy) ans++;
            if(ox&&oy) ans+=calc(y,x,mx,r);
        }else{
            ans=calc(x,y,mx,r);
            if(ox) ans+=1+calc(mx,y,mx,r);
            if(oy) ans+=1+calc(x,mx,mx,r);
            if(ox&&oy) ans+=1+calc(mx,x,mx,r)+calc(y,mx,mx,r)+calc(y,x,mx,r);
        }
        printf("%d\n",ans);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    in(c);
    // c=1;
    if(c>=3) sub1();
    else if(c==2) sub2();
    else if(c==1) sub3();
    return 0;
}
//13:09 36pts.
//13:30 40pts.
//