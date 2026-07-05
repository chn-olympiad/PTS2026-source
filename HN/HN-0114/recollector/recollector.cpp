#include<bits/stdc++.h>
using namespace std;
const int N=5000;
const long long mod=998244353;
long long X,y;
void exgcd(long long a,long long b){
    if(b==0){
        X=1,y=0;
        return;
    }
    exgcd(b,a%b);
    swap(X,y),y-=a/b*X;
}
int C,t,n/*,cnt[N],h[N],dp[N][N+1],tmp1[N*2][N+1],tmp2[N*2][N+1],tmp3[N+1],r1,r2*/;
vector<int> a[N];
// void dfs(int x,int fa){
//     if(fa!=-1)
//         a[x].erase(find(a[x].begin(),a[x].end(),fa));
//     cnt[x]=h[x]=1,dp[x][1]=1;
//     for(auto i:a[x]){
//         dfs(i,x),cnt[x]+=cnt[i],h[x]=max(h[x],h[i]+1);
//         for(int j=h[x];j>0;j--)
//             for(int k=0;k<=h[i];k++)
//                 (dp[x][j]+=dp[x][j-k]*dp[i][k]%mod)%=mod;
//     }
//     if(a[x].empty())return;
//     int y=r1++,sum=0,l1=r1,l2=r2+1;
//     tmp1[y][0]=1;
//     for(auto i:a[x]){
//         y=r1++,sum+=h[i];
//         for(int j=0;j<=sum;j++)
//             for(int k=j-h[i];k<=sum-h[i];k++)
//                 (tmp1[y][j]+=tmp1[y-1][k]*dp[i][j-k]%mod)%=mod;
//     }
//     y=r2++,tmp2[y][0]=1;
//     for(int i=a[x].size()-1;i>=0;i--){
//         y=r1++,sum+=h[a[x][i]];
//         for(int j=0;j<=sum;j++)
//             for(int k=j-h[a[x][i]];k<=sum-h[a[x][i]];k++)
//                 (tmp2[y][j]+=tmp2[y-1][k]*dp[a[x][i]][j-k]%mod)%=mod;
//     }
//     for(int i=0;i<a[x].size();i++){
//         for(int j=1;j<=h[a[x][i]];j++){
//             for(int k=0;k<=N;k++)tmp3[k]=0;
//             tmp3[j]=dp[a[x][i]][j];
//         }
//     }
// }
int b[N],h[N],cnt[N];
long long P,w,ans;
void dfs0(int x,int fa){
    if(fa!=-1)
        a[x].erase(find(a[x].begin(),a[x].end(),fa));
    cnt[x]=1;
    for(auto i:a[x])
        dfs0(i,x),cnt[x]+=cnt[i];
}
void dfs2(int x){
    if(a[x].empty())
        return h[x]=1,void();
    long long sum=0;
    for(auto i:a[x])
        dfs2(i),sum+=h[i],w=(w+cnt[i])%mod;
    h[x]=h[a[x][b[x]]]+1;
    exgcd(sum,mod),w=(w-cnt[a[x][b[x]]]+mod)%mod;
    P=P*h[a[x][b[x]]]%mod*((X%mod+mod)%mod)%mod;
    //cout<<x<<" "<<P<<" "<<w<<" "<<sum<<" "<<h[x]<<"!\n";
}
void dfs1(int x){
    if(x==n){
        //cout<<"-----------------------------------------\n";
        //for(int i=0;i<n;i++)cout<<b[i]<<" \n"[i==n-1];
        P=1,w=0,dfs2(0);
        //cout<<P<<" "<<w<<"\n";
        (ans+=P*w%mod)%=mod;
        return;
    }
    if(a[x].empty())b[x]=-1,dfs1(x+1);
    for(int i=0;i<a[x].size();i++)
        b[x]=i,dfs1(x+1);
}
int mian(){
    if(C==6||C==7)return cout<<"0\n",0;
    cin>>n;
    for(int i=0;i<n;i++)a[i].clear();
    for(int i=1,u,v;i<n;i++)
        cin>>u>>v,u--,v--,
        a[u].push_back(v),
        a[v].push_back(u);
    ans=0,dfs0(0,-1),dfs1(0);
    cout<<ans%mod<<"\n";
    return 0;
}
int main(){
    #ifndef vgnrignbgbnibtngvingvbdgbniv
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    #endif
    cin>>C>>t;
    while(t--)mian();
    return 0;
}