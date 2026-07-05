#include <bits/stdc++.h>
using namespace std;
int c,n,m,s,t,ox,oy,r,head[100010],tot[100010],cnt,reach[100010];
struct edge{int to,nxt;}e[200010];
void add_edge(int u,int v) {
    e[++cnt].to=v;
    e[cnt].nxt=head[u];
    head[u]=cnt;
}
int find_center() {
    for(int i=1;i<=n;i++) if(tot[i]>1) return i;
}
vector<int> nowx,nowy;
void solve1() {
    int cent=find_center();
    nowx.clear(),nowy.clear();
    if(!ox) nowx.push_back(s);
    else {
        nowx.push_back(s),nowx.push_back(t);
        if(s!=cent&&t!=cent) nowx.push_back(cent);
    }
    if(!oy) nowy.push_back(t);
    else {
        nowy.push_back(s),nowy.push_back(t);
        if(s!=cent&&t!=cent) nowy.push_back(cent);
    }
    int ans=0;
    for(auto x:nowx) {
        bool flag=(x==cent);
        for(auto y:nowy) {
            if(!flag&&(r>=2&&(y==x||y==cent)||r>=3)) ans++;
            else if(flag) {
                if((r>=1&&y==cent)||r>=2) ans++;
            }
        }
    }
    cout<<ans<<'\n';
}
int totcnt[100010],leaves[100010];
int dfs(int x,int father) {
    bool flag=0;
    int sum=0;
    for(int i=head[x];i;i=e[i].nxt) {
        int v=e[i].to;
        if(v==father) continue;
        flag=1;
        sum+=dfs(v,x);
        leaves[x]+=leaves[v]; 
    }
    if(!flag) {leaves[x]=1; return 0;}
    totcnt[x]=sum+leaves[x];
    return totcnt[x];
}
int b[100010];
bool cmp(int a,int b) {return a>b;}
void solve5_8() {
    memset(totcnt,0,n+1*sizeof(int));
    memset(leaves,0,n+1*sizeof(int));
    dfs(s,0);
    sort(totcnt+1,totcnt+n+1,cmp);
    for(int i=1;i<=n;i++) {b[i]=totcnt[i];}
    int len=unique(b+1,b+n+1)-b-1;
    // cout<<len<<'\n';
    int rk=lower_bound(b+1,b+len+1,totcnt[t])-b-1;
    if(rk<=r) cout<<"1"<<'\n';
    else cout<<"0"<<'\n';
}
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1,u,v;i<=n-1;i++) {
        cin>>u>>v;
        reach[u]=v; reach[v]=u;
        add_edge(u,v); add_edge(v,u);
        tot[u]++; tot[v]++;
    }
    cin>>m;
    for(int i=1;i<=m;i++) {
        cin>>s>>t>>ox>>oy>>r;
        if(c==1) solve1();
        if(c>=5&&c<=8) solve5_8();
    }
    return 0;
}
