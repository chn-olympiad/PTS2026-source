#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5e3+10;
const int N=5e3;
const int mod=998244353;
int g[MAXN][MAXN],ans;
int n,sz[MAXN],R[MAXN],L[MAXN];
int cl[MAXN],cr[MAXN];
vector<int>vec[MAXN];
void dfs(int now,int f){
    R[now]=1;int son=0;L[now]=n+1;sz[now]=1;
    for(int to:vec[now]){
        if(to==f) continue;
        dfs(to,now);sz[now]+=sz[to];
        R[now]=max(R[now],R[to]+1);
        L[now]=min(L[now],L[to]+1);++son;
    }if(!son) L[now]=1;
}
void add(int &x,int y){
    x+=y;if(x>=mod) x-=mod;
}
int pre[MAXN][MAXN],suf[MAXN][MAXN],inv[MAXN];
void dfs1(int now,int f){
    int l=0,r=0;
    for(int to:vec[now]){
        if(to==f) continue;
        dfs1(to,now);
    }vector<int>v;
    for(int to:vec[now]){
        if(to==f) continue;
        v.push_back(to);
    }
    if(v.size()==0) g[now][1]=1;
    for(int j=0;j<v.size();++j){
        int to=v[j];
        for(int i=0;i<=n;++i) pre[j][i]=0;
        for(int i=l;i<=r;i++){
            for(int k=L[to];k<=R[to];++k){
                if(!j) pre[j][i+k]=g[to][k];
                else add(pre[j][i+k],1ll*pre[j-1][i]*g[to][k]%mod);
            }
        }l+=L[to];r+=R[to];cl[j]=l;cr[j]=r;
    }l=0,r=0;
    for(int j=v.size()-1;j>=0;j--){
        int to=v[j];
        for(int i=0;i<=n;++i) suf[j][i]=0;
        for(int i=l;i<=r;i++){
            for(int k=L[to];k<=R[to];++k){
                if(j+1==v.size()) suf[j][i+k]=g[to][k];
                else add(suf[j][i+k],1ll*suf[j+1][i]*g[to][k]%mod);
            }
        }l+=L[to];r+=R[to];
    }
    for(int j=0;j<v.size();++j){
        int to=v[j];
        for(int s=l-L[to];s<=r-R[to];++s){
            int w=1;
            if(v.size()!=1){
                if(!j) w=suf[j+1][s];
                else if(j+1==v.size()) w=pre[j-1][s];
                else{
                    w=0;for(int l=cl[j-1];l<=cr[j-1];l++) add(w,1ll*pre[j-1][l]*suf[j+1][s-l]%mod);
                }
            }
            for(int len=L[to];len<=R[to];len++){
                add(ans,1ll*sz[to]*s%mod*inv[len+s]%mod*w%mod*g[to][len]%mod);
                add(g[now][len+1],1ll*g[to][len]*len%mod*inv[len+s]%mod*w%mod);
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL),cout.tie(NULL);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;cin>>c>>T;
    inv[1]=1;
    for(int i=2;i<=N;i++) inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
    while(T--){
        cin>>n;ans=0;
        memset(g,0,sizeof(g));
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            vec[u].push_back(v);
            vec[v].push_back(u);
        }dfs(1,0);dfs1(1,0);cout<<ans<<'\n';
        for(int i=1;i<=n;i++) vec[i].clear(); 
    }
    return 0;
}