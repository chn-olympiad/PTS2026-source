//100+30
//8:40 it's easy but idk do i have logs
//9:05 wtf the expectation isn't linear
//9:20 oh brute force is not n^3 but n^2
//9:50 passed I'm dizzy
//10:15 the points I can get is equal to my noip now but i don't wanna do it now.
//12:50 I realized that I can't do C of T2
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,M=998244353;
int dp[N][N],avg[N],cho[N],siz[N],sm[N],cur[N],tmp[N],inv[N],n,T;
int pw(int a,int t){
    if(!t)return 1;
    int x=pw(a,t>>1);
    x=x*x%M;
    if(t&1)x=x*a%M;
    return x;
}
inline void mul(int lc,int rc,int u){
    memset(tmp,0,sizeof(tmp));
    for(int i=0;i<=lc;i++)
        for(int j=0;j<=rc;j++)
            (tmp[i+j]+=(sm[i]*dp[u][j]))%=M;
    for(int i=0;i<=lc+rc;i++)
        sm[i]=tmp[i];
}
inline void div(int lc,int rc,int u){
    while(!dp[u][rc])rc--;
    while(!sm[lc])lc--;
    memset(tmp,0,sizeof(tmp));
    int I=pw(dp[u][rc],M-2);
    for(int i=lc;i>=rc;i--){
        tmp[i-rc]=sm[i]*I%M;
        for(int j=i;j>=i-rc;j--)
            (sm[j]+=M*M-dp[u][j-i+rc]*tmp[i-rc])%=M;
    }
    for(int i=0;i<=lc+rc;i++)
        sm[i]=tmp[i];
}
vector<int> E[N];
void dfs(int u,int f){
    int ssz=E[u].size()-!!f;
    siz[u]=1;
    if(!ssz){
        dp[u][1]=avg[u]=1;
        return;
    }
    int sc=0;
    for(int it:E[u])
        if(it^f)
            dfs(it,u),siz[u]+=siz[it],sc++;
    if(sc==1){
        for(int it:E[u])
            if(it^f){
                cho[it]=1;
                for(int j=0;j<=siz[it];j++)dp[u][j+1]=dp[it][j];
            }
        return;
    }
    memset(sm,0,sizeof(sm)),sm[0]=1;
    int d=0;
    for(int it:E[u])
        if(it^f)
            mul(d,siz[it],it),d+=siz[it];
    for(int it:E[u])if(it^f){
        div(d,siz[it],it);
        for(int j=1;j<=siz[it];j++)
            for(int k=0;k<=d-siz[it];k++){
                int prob=j*inv[j+k]%M*dp[it][j]%M*sm[k]%M;
                (dp[u][j+1]+=prob)%=M;
                (cho[it]+=prob)%=M;
            }
        mul(d-siz[it],siz[it],it);
    }
}
void solve(){
    memset(dp,0,sizeof(dp));
    memset(avg,0,sizeof(avg));
    memset(cho,0,sizeof(cho));
    memset(siz,0,sizeof(siz));
    for(int i=0;i<N;i++)E[i].clear();
    cin>>n;
    for(int i=1,l,r;i<n;i++)cin>>l>>r,E[l].push_back(r),E[r].push_back(l);
    dfs(1,0);
    int S=0;
    for(int i=2;i<=n;i++)(S+=siz[i]*(M+1-cho[i]))%=M;
    cout<<S<<'\n';
}
main(){
    freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
    cin>>T>>T;
    for(int i=0;i<N;i++)inv[i]=pw(i,M-2);
    while(T--)solve();
}
/*
My white bird please do not gaze backwards,
Please fly me away beyond the world,
Away beyond the world...
To where our souls were given birth.
*/
/*
g++ -std=gnu++14 -O2 -fsanitize=address recollector.cpp -o recollector
g++ -std=gnu++14 -O2 recollector.cpp -o recollector
./recollector
*/
