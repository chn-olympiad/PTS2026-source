#include<bits/stdc++.h>
#define eb emplace_back
#define rg(x) x.begin(),x.end()
#define pii pair<int,int>
#define per(i,a,b) for(int i=(a);i>=(b);i--)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
using namespace std;

const int N=1e5+10;

int n,q,cid,h[N],d[N],rk[N],p[N];
vector<int> g[N],vt[N],son[N];
bool cmp(int x,int y){
    if(h[x]!=h[y]) return h[x]>h[y];
    if(rk[x]!=rk[y]) return rk[x]>rk[y];
}
bool cp(int x,int y){
    int n=min(son[x].size(),son[y].size());
    rep(i,0,n-1){
        int u=son[x][i],v=son[y][i];
        if(h[u]!=h[v]||rk[u]!=rk[v]) return !cmp(u,v);
    }
    return son[x].size()<son[y].size();
}
bool CP(int x,int y){
    int n=min(son[x].size(),son[y].size());
    rep(i,0,n-1)if(cmp(son[x][i],son[y][i])!=-1) return cmp(son[x][i],son[y][i]);
    return son[x].size()<son[y].size();
}
void dfs(int u,int fa){
    h[u]=1;
    for(int v:g[u])if(v^fa){
        dfs(v,u),h[u]=max(h[u],h[v]+1);
        for(int w:son[v]) son[u].eb(w);
        son[u].eb(v);
    }
    vt[h[u]].eb(u);
}
signed main(){
    freopen("industry1.in","r",stdin);
    freopen("industry1.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
    cin>>cid>>n;
    rep(i,2,n){
        int u,v;cin>>u>>v;
        g[u].eb(v);g[v].eb(u);
    }
    cin>>q;
    while(q--){
        int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
        rep(i,1,n) vt[i].clear(),son[i].clear(),rk[i]=h[i]=0;
        dfs(s,0);
        for(int x:vt[1]) rk[x]=1;
        rep(i,2,h[s]){
            sort(rg(vt[i]),CP);
            int idx=0,lst=0;
            for(int x:vt[i]){
                sort(rg(son[x]),cmp);
                if(!lst||cp(x,lst)!=-1) rk[x]=++idx;
                else rk[x]=idx;
                lst=x;
            }
        }
        rep(i,1,n) p[i]=i;
        sort(p+1,p+n+1,cmp);
        reverse(p+1,p+n+1);
        int lst=0,cnt=0,idx=0;
        rep(i,1,n){
            int x=p[i];
            if(!lst||rk[x]!=rk[lst]||h[x]!=h[lst]) idx++;
            if(idx>r) break;
            if(x==t) cnt=1;
        }
        printf("%d\n",cnt);
    }
    return 0;
}
