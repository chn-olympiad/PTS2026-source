#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010;
const int p=998244353;
int n,ans;
int sz[N],f[N][N],len[N];
int inv[N];
int ln[N],tot,pre[N],suf[N],h[N][N],h2[N][N],mg[N];
vector<int> g[N];
void add(int &x,int y){
    x=(x+y)%p;
}
void dfs(int x,int fa){
    sz[x]=1,len[x]=1;
    for(int v:g[x]){
        if(v==fa) continue;
        dfs(v,x);
        sz[x]+=sz[v];
        len[x]=max(len[x],len[v]+1);
    }
    for(int i=0;i<=len[x];i++) f[x][i]=0;
//    cout<<x<<"\n";
    tot=0;
    for(int v:g[x]){
        if(v==fa) continue;
        ln[++tot]=v;
    }
    if(tot==0) return f[x][1]=1,void();
    pre[0]=0;
    for(int i=1;i<=tot;i++) pre[i]=pre[i-1]+len[ln[i]];
    suf[tot+1]=0;
    for(int i=tot;i>=1;i--) suf[i]=suf[i+1]+len[ln[i]];
    h[0][0]=1;
    for(int i=1;i<=tot;i++){
        for(int j=0;j<=pre[i];j++) h[i][j]=0;
        for(int j=0;j<=pre[i-1];j++){
            for(int k=0;k<=len[ln[i]];k++){
                add(h[i][j+k],h[i-1][j]*f[ln[i]][k]);
            }
        }
//        for(int j=0;j<=pre[i];j++) cout<<h[i][j]<<" ";
//        cout<<"\n";
    }
    h2[tot+1][0]=1;
    for(int i=tot;i>=1;i--){
        for(int j=0;j<=suf[i];j++) h2[i][j]=0;
        for(int j=0;j<=suf[i+1];j++){
            for(int k=0;k<=len[ln[i]];k++){
                add(h2[i][j+k],h2[i+1][j]*f[ln[i]][k]);
            }
        }
    }
    for(int i=1;i<=tot;i++){
        int all=pre[i-1]+suf[i+1];
        for(int i=0;i<=all;i++) mg[i]=0;
        for(int j=0;j<=pre[i-1];j++){
            for(int k=0;k<=suf[i+1];k++){
                add(mg[j+k],h[i-1][j]*h2[i+1][k]);
            }
        }
        int pq=0;
        for(int j=0;j<=len[ln[i]];j++){
            for(int k=0;k<=all;k++){
                int val=f[ln[i]][j]*mg[k]%p*j%p*inv[j+k]%p;
//                cout<<ln[i]<<" "<<j<<" "<<val<<"\n";
                add(f[x][j+1],val);
                add(pq,val);
            }
        }
        add(ans,sz[ln[i]]*(1+p-pq)%p);
    }
}
void solve(){
    cin>>n;
    inv[1]=1;
    for(int i=2;i<=n;i++) inv[i]=(p-p/i)*inv[p%i]%p;
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
    int __,_;
    cin>>__>>_;
    while(_--) solve();
    return 0;
}
