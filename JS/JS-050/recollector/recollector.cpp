#include<bits/stdc++.h>
using namespace std;
int read(){
    char ch=getchar();
    int n=0,f=1;
    while(!isdigit(ch)){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        n=n*10+ch-'0';
        ch=getchar();
    }
    return n*f;
}
bool Mbe;
int n;
const int mod=998244353;
int qkp(int b,int p){
    int r=1;
    while(p){
        if(p&1)r=1ll*r*b%mod;
        p/=2;
        b=1ll*b*b%mod;
    }
    return r;
}
vector<int> e[5005];
int iv[5005];
int dp[5005][5005],pre[5005][5005],suf[5005][5005],pres[5005],sufs[5005];
int dep[5005],mxdep[5005];
int ans[5005],sz[5005];
void dfs_init(int x,int f){
    mxdep[x]=dep[x];sz[x]=1;
    for(auto v:e[x]){
        if(v==f)continue;
        dep[v]=dep[x]+1;
        dfs_init(v,x);
        mxdep[x]=max(mxdep[x],mxdep[v]);sz[x]+=sz[v];
    }
}
int cnt;
void dfs(int x,int f){
    for(int i=0;i<=mxdep[x];i++)dp[x][i]=0;
    vector<int> son;
    for(auto v:e[x]){
        if(v==f)continue;
        son.push_back(v);
        dfs(v,x);
    }
    if(son.empty()){
        dp[x][1]=1;
        return;
    }
    int len=(int)son.size();
   // cerr<<(int)son.size()<<"\n";
    for(int i=0;i<=sz[x];i++)pre[0][i]=suf[len][i]=0;
    pre[0][0]=1;
    pres[0]=0;suf[len][0]=1;
    sufs[len]=0;
    if(len==1){
        for(int i=0;i<=mxdep[son[0]];i++){
            pre[1][i]=suf[0][i]=dp[son[0]][i];
        }
        pres[1]=mxdep[son[0]],sufs[0]=mxdep[son[0]];
    }
    else{
    for(int i=0;i<len;i++){
        for(int j=0;j<=pres[i]+mxdep[son[i]];j++)pre[i+1][j]=0;
        for(int j=0;j<=pres[i];j++){
            if(!pre[i][j])continue;
            for(int k=1;k<=mxdep[son[i]];k++){
                if(!dp[son[i]][k])continue;
                //cnt++;
                pre[i+1][j+k]+=1ll*pre[i][j]*dp[son[i]][k]%mod;
                if(pre[i+1][j+k]>=mod)pre[i+1][j+k]-=mod;
            }
        }
        pres[i+1]=pres[i]+mxdep[son[i]];
    }
    for(int i=len-1;i>=0;i--){
        for(int j=0;j<=sufs[i+1]+mxdep[son[i]];j++)suf[i][j]=0;
        for(int j=0;j<=sufs[i+1];j++){
            if(!suf[i+1][j])continue;
            for(int k=1;k<=mxdep[son[i]];k++){
                suf[i][j+k]+=1ll*suf[i+1][j]*dp[son[i]][k]%mod;
                if(suf[i][j+k]>=mod)suf[i][j+k]-=mod;
            }
        }
        sufs[i]=sufs[i+1]+mxdep[son[i]];
    }
    }
    //return;
    for(int i=0;i<len;i++){
        int v=son[i];
        vector<int> rec(pres[i]+sufs[i+1]+1,0);
        for(int j=0;j<=pres[i];j++){
            if(!pre[i][j])continue;
            for(int k=0;k<=sufs[i+1];k++){
                //cnt++;
                rec[j+k]+=1ll*pre[i][j]*suf[i+1][k]%mod;
                if(rec[j+k]>=mod)rec[j+k]-=mod;
            }
        }
        for(int j=1;j<=mxdep[v];j++){
            //get weight from v, with a length of i.
            //we need to get: 
            int co=1ll*dp[v][j]*j%mod;
            int s=0;
            for(int k=0;k<=pres[i]+sufs[i+1];k++){
                //cnt++;
                s+=1ll*rec[k]*iv[j+k]%mod;
                if(s>=mod)s-=mod;
            }
            s=1ll*co*s%mod;
            dp[x][j+1]+=s,ans[v]+=s;
            if(dp[x][j+1]>=mod)dp[x][j+1]-=mod;
            if(ans[v]>=mod)ans[v]-=mod;
        }
        ans[v]=(mod+1-ans[v])%mod;
    }
}
void dfs2(int x,int f){
    for(auto v:e[x]){
        if(v==f)continue;
        ans[v]+=ans[x];
        ans[v]%=mod;
        dfs2(v,x);
    }
}
void solve(){
    n=read();cnt=0;
    for(int i=1;i<=n;i++)e[i].clear(),ans[i]=0;
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        e[u].push_back(v),e[v].push_back(u);
    }
    //return;
    dfs_init(1,0);
    for(int i=1;i<=n;i++)mxdep[i]-=dep[i]-1;
    dfs(1,0);
    dfs2(1,0);
    int res=0;
    for(int i=2;i<=n;i++)res+=ans[i],res%=mod;
    cout<<res<<"\n";
    //cerr<<cnt<<"\n";
}
bool Med;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //cerr<<(&Mbe-&Med)/1048576.00<<"MB\n";
    for(int i=0;i<5005;i++)iv[i]=qkp(i,mod-2);
    int c=read(),t=read();
    while(t--)solve();
    return 0;
}
/*
g++ -std=c++14 -O2 -fsanitize=address,undefined -Wall -Wextra recollector.cpp -o recollector
*/