#include <bits/stdc++.h>
using namespace std;
#define il inline
const int N=1e5+5;
int cid,n,M;
struct edge {
    int v,nxt;
}e[N<<1];
int head[N],et=0,mx[N],sum[N],mx1[N],sum1[N],mx2[N],sum2[N];
bool cmp(int x,int y){return x>y;}
il void add(int u,int v) {e[++et].v=v;e[et].nxt=head[u];head[u]=et;}
int dep[N],f[N][20],siz[N];
il void dfs(int u,int fa) {mx[u]=dep[u]=dep[fa]+1;f[u][0]=fa;siz[u]=1;sum[u]=1;mx1[u]=0,sum1[u]=0;mx2[u]=sum2[u]=0;
    for(int i=1;i<=19;i++)f[u][i]=f[f[u][i-1]][i-1];
    for(int i=head[u];i;i=e[i].nxt) {
        int v=e[i].v;if(v==fa)continue;
        dfs(v,u);siz[u]+=siz[v];
        if(mx[u]<mx[v]) {
            mx1[u]=mx[u],sum1[u]=sum[u];
            mx[u]=mx[v],sum[u]=sum[v];
        }
        else if(mx[u]==mx[v])sum[u]+=sum[v];
        else {
            if(mx1[u]<mx[v]) {
                mx2[u]=mx1[u],sum2[u]=sum1[u];
                mx1[u]=mx[v],sum1[u]=sum[v];
            }
            else if(mx1[u]==mx[v])sum1[u]+=sum[v];
            else {
                if(mx2[u]<mx[v])mx2[u]=mx[v],sum2[u]=sum[v];
                else if(mx2[u]==mx[v])sum2[u]+=sum[v];
            }
        }
    }
}
il int getlca(int u,int v) {
    if(dep[u]<dep[v])swap(u,v);
    for(int i=19;i>=0;i--)if(dep[f[u][i]]>=dep[v])u=f[u][i];
    if(u==v)return u;
    for(int i=19;i>=0;i--)if(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
    return f[u][0];
}
il void solve(int s,int t,int r) {
    dfs(s,0);int num=1;
    for(int i=1;i<=n;i++) {
        if(i==t)continue;
        if(mx[i]-dep[i]>mx[t]-dep[t]) {
            num++;
        }else if(mx[i]-dep[i]==mx[t]-dep[t]) {
            if(sum[i]>sum[t])num++;
            else if(sum[i]==sum[t]&&sum1[i]>sum1[t])num++;
        }
    }cout<<(num<=r?1:0)<<'\n';
}
int main() {
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>cid>>n;
    for(int i=1,u,v;i<n;i++) {
        cin>>u>>v;add(u,v),add(v,u);
    }dfs(1,0);
    cin>>M;int s,t,ox,oy,r;
    while(M--) {
        cin>>s>>t>>ox>>oy>>r;
        if(r==1) {
            if(!ox&&!oy) {
                if(s!=t)cout<<"0\n";
                else cout<<"1\n";
            } else if((ox&&!oy)||(!ox&&oy)) {
                cout<<"1\n";
            } else {
                cout<<dep[s]+dep[t]-2*dep[getlca(s,t)]+1<<'\n';
            }  
        } else {
            solve(s,t,r);
        }
    }
    return 0; 
}