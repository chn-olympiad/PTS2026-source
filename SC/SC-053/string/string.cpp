#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=55,K=2005;
namespace bf{
    int s[N],t[N];
    int n,len,fd,k;
    string S;
    void dfs(int now){
        if(fd)return;
        if(now==len+1){
            int fl=0,cnt=0;
            for(int l=1;l<=len;l++){
                string str="";
                for(int r=l;r<=len;r++){
                    str+=(t[r]+'0');
                    if(str==S)fl=1;
                    if(str<S)cnt++;
                }
            }
            if(cnt==k&&fl){
                fd=1;
                for(int i=1;i<=len;i++)cout<<t[i];cout<<'\n';
            }
            return;
        }
        t[now]=0;
        dfs(now+1);
        t[now]=1;
        dfs(now+1);
    }
    void solve(){
        cin>>n>>k>>S;
        fd=0;
        for(len=1;len<=15;len++)dfs(1);
        if(!fd)return cout<<"Impossible\n",void();
    }
}
namespace sub1{
    int n,k;
    string S;
    int dp[N][K],lst[N][K];
    void out(int x,int y){
        if(x==0)return;
        if(lst[x][y]==y)return out(x-1,y);
        out(x-1,lst[x][y]);
        cout<<1;
        for(int i=1;i<=x;i++)cout<<0;
    }
    void solve(){
        memset(dp,0x3f,sizeof(dp));
        memset(lst,0,sizeof(lst));
        cin>>n>>k>>S;
        if(n==1){
            if(k!=0)return cout<<"Impossible\n",void();
            return cout<<"0\n",void();
        }
        int now=(n+1)*n/2-1;
        k-=now;
        if(k<0)return cout<<"Impossible\n",void();
        dp[0][0]=0;
        for(int i=1;i<n;i++){
            for(int j=0;j<=k;j++)dp[i][j]=dp[i-1][j],lst[i][j]=j;
            for(int j=0;j<=k-(i+1)*i/2;j++){
                int nj=j+i*(i+1)/2;
                if(dp[i][nj]>dp[i-1][j]+(i+1))dp[i][nj]=dp[i-1][j]+(i+1),lst[i][nj]=j;
            }
        }
        int sum=0,ans=1e9,id=0,tl=0;
        for(int len=0;sum<=k;len++){
            if(len+dp[n-1][k-sum]<ans){
                ans=len+dp[n-1][k-sum];
                id=k-sum,tl=len;
            }
            sum+=n-1;
        }
        if(ans>1e9)return cout<<"Impossible\n",void();
        for(int i=1;i<=n+tl;i++)cout<<0;
        out(n-1,id);
        cout<<'\n';
    }
}
signed main(){
     freopen("string.in","r",stdin);
     freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int c,T;cin>>c>>T;
    if(c<=3){
        while(T--)bf::solve();
        return 0;
    }
    if(c<=6){
        while(T--)sub1::solve();
        return 0;
    }
    return 0;
}