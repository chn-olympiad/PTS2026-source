#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
const int N=5e3+5;
int id,T,n,ans,siz[N],dp[N],arr[N],P[N];
vector<int> gg[N];
vector<pair<int,int> > son[N];
int qpow(int a,int k){
    int res=1;
    while(k){
        if(k&1) res=res*a%mod;
        a=a*a%mod;
        k>>=1;
    }
    return res;
}
inline void dfs(int x,int f){//siz,son
    siz[x]=1;
    if(gg[x].size()==1) son[x].push_back({1,1});
    for(int i=0;(unsigned int)i<gg[x].size();i++){
        int v=gg[x][i];
        if(v==f) continue;
        dfs(v,x);
        siz[x]+=siz[v];
    }
    // cout<<"x="<<x<<'\n';
    for(int i=0;(unsigned int)i<gg[x].size();i++){
        int op=gg[x][i];
        for(int j=0;j<siz[x];j++) dp[j]=0;
        dp[0]=1;
        if(op==f) continue;
        for(int j=0;(unsigned int)j<gg[x].size();j++){
            if(i==j) continue;
            int v=gg[x][j];
            if(v==f) continue;
            for(int k=0;(unsigned int)k<son[v].size();k++){
                pair<int,int> w=son[v][k];
                for(int l=w.first;l<=siz[x];l++){
                    if(dp[l-w.first]) arr[l]=(arr[l]+dp[l-w.first]*w.second%mod);
                }
            }
            for(int l=0;l<=siz[x];l++) dp[l]=arr[l]%mod,arr[l]=0;
        }
        for(int j=0;j<son[op].size();j++){
            pair<int,int> q=son[op][j];
            for(int k=0;k<=siz[x];k++){
                // cout<<op<<" "<<k<<" "<<q.first<<" "<<dp[k]<<" "<<q.second*(q.first*qpow((q.first+k)*dp[k]%mod,mod-2)%mod)%mod<<'\n';
                if(dp[k]) P[q.first+1]=(P[q.first+1]+q.second*(q.first*dp[k]%mod*qpow((q.first+k),mod-2)%mod)%mod)%mod;
                if(dp[k]) ans=(ans+(siz[x]-siz[op]-1)*q.second%mod*dp[k]%mod*(q.first*qpow((q.first+k)%mod,mod-2)%mod))%mod;
            }
        }
        // for(int j=0;j<=siz[x];j++){
        //     cout<<"siz="<<j<<" "<<P[j]<<'\n';
        // }
    }
    for(int i=0;i<=siz[x];i++) if(P[i]) son[x].push_back({i,P[i]});
    for(int i=0;i<=siz[x];i++) P[i]=0,dp[i]=0,arr[i]=0;
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // auto st=clock();
    scanf("%lld%lld",&id,&T);
    while(T--){
        scanf("%lld",&n);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%lld%lld",&u,&v);
            gg[u].push_back(v);
            gg[v].push_back(u);
        }
        dfs(1,1);
        // for(int i=1;i<=n;i++){
        //     cout<<"i="<<i<<'\n';
        //     for(int j=0;j<son[i].size();j++){
        //         pair<int,int> kk=son[i][j];
        //         cout<<kk.first<<" "<<kk.second<<'\n';
        //     }
        // }
        printf("%lld\n",ans);
        for(int i=1;i<=n;i++){
            gg[i].clear();
            siz[i]=0;
            son[i].clear();
            dp[i]=0;
            arr[i]=0;
            ans=0;
        }
    }
    // int ll=7;
    // cout<<(4ll,mod-2)%mod<<" "<<qpow(4,mod-2)%mod<<'\n';
    // cout<<(int)(clock()-st)<<'\n';
    return 0;
}
//g++ 1.cpp -Wall -Wextra -Wshadow -std=gnu++14 -O2 -static -o 1.exe -fsanitize=undefined,address
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/