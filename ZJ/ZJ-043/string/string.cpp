#include <bits/stdc++.h>
using namespace std;
constexpr int N=2e2+2,inf=0x3f3f3f3f;
void solve(){
    
}
void subtask1(){
    int n,k;cin>>n>>k;
    string s;cin>>s;
    for(int len=n;len<=15;len++){
        for(int i=0;i<1<<len;i++){
            string res;
            for(int j=0;j<len;j++)res.push_back((i>>j&1)^48);
            if(!res.find(s))continue;
            int sum=0;
            for(int j=0;j<len;j++)for(int k=j;k<len;k++)if(res.substr(j,k-j+1)<s)sum++;
            if(sum==k){cout<<res<<'\n';return;}
        }
    }
    cout<<"Impossible\n";
}
void subtask2(){
    int n,k;cin>>n>>k;
    string s;cin>>s;
    auto calc=[](int len,int n){return len>=n?1ll*(len+len-n+2)*(n-1)/2:1ll*len*(len+1)/2;};
    vector<int>f(k),dp(k+1,inf);
    for(int i=1;i<k;i++)f[i]=calc(i,n);
    dp[0]=-1;
    for(int i=1;i<k;i++)for(int j=0;j+f[i]<=k;j++)dp[j+f[i]]=min(dp[j+f[i]],dp[j]+i+1);
    int p=k,i=k-1;
    for(;i;i--)if(p>=f[i]&&dp[p]==dp[p-f[i]]+i+1){
        if(i<n){cout<<"Impossible\n";return;}
        for(int j=0;j<i;j++)cout<<'0';
        p-=f[i];
        break;
    }
    for(;p;p-=f[i]){
        cout<<'1';
        for(;i;i--)if(p>=f[i]&&dp[p]==dp[p-f[i]]+i+1){
            for(int j=0;j<i;j++)cout<<'0';
            break;
        }
    }
    cout<<'\n';
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;cin>>c>>t;
    while(t--){
        if(1<=c&&c<=3)subtask1();
        if(4<=c&&c<=6)subtask2();
        solve();
    }
    return 0;
}