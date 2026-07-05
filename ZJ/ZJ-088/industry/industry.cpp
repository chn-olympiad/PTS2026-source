#include<bits/stdc++.h>
#define ull unsigned long long
using namespace std;
const int base=2333;
int C,n,m;
struct E{
    int nxt,to;
}e[200005];
int tot=1,head[100005],c[300005],idd,d[300005],rk[300005];
void add(int u,int v){
    e[++tot].nxt=head[u];
    e[tot].to=v;
    head[u]=tot;
}
bool vis[300005];
map<vector<int>,int> mp;
vector<int> e2[300005],g[300005];
vector<ull> h[300005];
void dfs(int p,int fa,int id){
    vector<int> ve;
    for(int i=head[p];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa)continue;
        if(!vis[i])dfs(v,p,i),vis[i]=1;
        ve.push_back(c[i]);
    }
    sort(ve.begin(),ve.end());
    if(mp.find(ve)==mp.end()){
        mp[ve]=++idd;
        g[idd]=ve;
    }
    c[id]=mp[ve];
}
struct P{
    int x;
    P(int _x){
        x=_x;
    }
    bool friend operator<(P a,P b){
        int x=a.x,y=b.x;
        if(!g[x].size()||!g[y].size())return g[x].size()<g[y].size();
        int l=0,r=min(g[x].size()-1,g[y].size()-1);
        if(h[x][r]==h[y][r])return g[x].size()>g[y].size();
        while(l<=r){
            int mid=l+r>>1;
            if(h[x][mid]!=h[y][mid])r=mid-1;
            else l=mid+1;
        }
        return rk[g[x][r+1]]<rk[g[y][r+1]];
    }
};
set<P> s;
bool cmp(int x,int y){
    return rk[x]<rk[y];
}
void rebuild(){
    int w=0;
    for(P u:s)rk[u.x]=++w;
}
void topo(){
    queue<int> q;
    for(int i=1;i<=idd;i++){
        for(int j:g[i])e2[j].push_back(i),d[i]++;
    }
    for(int i=1;i<=idd;i++)if(!d[i])q.push(i);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        sort(g[u].begin(),g[u].end(),cmp);
        h[u].resize(g[u].size()+5);if(g[u].size())h[u][0]=g[u][0];
        for(int i=1;i<g[u].size();i++)h[u][i]=h[u][i-1]*base+g[u][i];
        s.insert(P(u));
        rebuild();
        for(int i:e2[u]){
            d[i]--;
            if(!d[i])q.push(i);
        }
    }
}
struct ST{
    #define ls p<<1
    #define rs p<<1|1
    int c[1200005];
    void pushup(int p){
        c[p]=c[ls]+c[rs];
    }
    void change(int p,int l,int r,int w,int v){
        if(l==r){
            c[p]+=v;
            return ;
        }
        int mid=l+r>>1;
        if(mid>=w)change(ls,l,mid,w,v);
        else change(rs,mid+1,r,w,v);
        pushup(p);
    }
    int query(int p,int l,int r,int L,int R){
        if(l>=L&&r<=R)return c[p];
        int mid=l+r>>1;
        if(mid>=L&&mid<R)return query(ls,l,mid,L,R);
        if(mid>=L)return query(ls,l,mid,L,R);
        return query(rs,mid+1,r,L,R);
    }
    int kth(int p,int l,int r,int k){
        if(l==r)return l;
        int mid=l+r>>1;
        if(c[rs]<k)return kth(ls,l,mid,k-c[rs]);
        return kth(rs,mid+1,r,k);
    }
}seg;
int res[300005];
void dfs3(int p,int fa,int la){
    res[p]=rk[c[la]];
    seg.change(1,1,idd,rk[c[la]],1);
    for(int i=head[p];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa)continue;
        dfs3(v,p,i);
    }
}
struct Q{
    int s,t,x,y,r;
}q[300005];
vector<int> qq[300005];
int ans[300005];
void dfs2(int p,int fa){
    for(int i:qq[p])ans[i]=res[q[i].t]>=seg.kth(1,1,idd,q[i].r);
    seg.change(1,1,idd,res[p],-1);
    int tmp=res[p];
    for(int i=head[p];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa)continue;
        seg.change(1,1,idd,res[p]=rk[c[i^1]],1);
        int tmp2=res[v];
        seg.change(1,1,idd,tmp2,-1);
        res[v]=rk[c[tot+v]];
        seg.change(1,1,idd,res[v],1);
        dfs2(v,p);
        seg.change(1,1,idd,res[v],-1);
        res[v]=tmp2;
        seg.change(1,1,idd,res[v],1);
        seg.change(1,1,idd,res[p],-1);
    }
    seg.change(1,1,idd,res[p]=tmp,1);
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        add(u,v),add(v,u);
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>q[i].s>>q[i].t>>q[i].x>>q[i].y>>q[i].r;
        qq[q[i].s].push_back(i);
    }
    for(int i=1;i<=n;i++)dfs(i,0,tot+i);
    topo();
    dfs3(1,0,tot+1);
    dfs2(1,0);
    for(int i=1;i<=m;i++)cout<<ans[i]<<endl;
    return 0;
}
/*
g++ industry/industry.cpp -o a -std=c++14 -O2 -static
./a < day2/industry/industry2.in > 1.out
diff day2/industry/industry2.ans 1.out
*/