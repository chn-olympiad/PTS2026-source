#include<bits/stdc++.h>
using namespace std;
int dp[3010][3010][2];
int p[3010];string s;
string ans;int n,k;
int check(string now){
    int cnt=0;
    for(int i=0;i<now.size();i++)for(int j=1;i+j-1<now.size();j++)if(now.substr(i,j)<s)cnt++;
    return cnt;
}
void dfs(string now){
    if(ans.size()<=now.size()||now.size()>15)return;
    int tmp=check(now);
    if(tmp==k&&now.find(s)<now.size()){
        ans=now;return;
    }
    else if(tmp>k)return;
    dfs(now+'0');
    dfs(now+'1');
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        for(auto x:s)if(x=='1')goto taska;
        //case s is all zero
        for(int i=1;i<=k;i++){
            if(i<n)p[i]=(i+1)*i/2;
            else p[i]=(i*2-n+2)*(n-1)/2;
        }
        memset(dp,0x3f,sizeof(dp));
        dp[0][0][0]=0;
        for(int i=1;i<=k;i++){
            for(int j=0;j<min(k+1,p[i]);j++)dp[i][j][1]=dp[i-1][j][1],dp[i][j][0]=dp[i-1][j][0];
            for(int j=p[i];j<=k;j++){
                if(i>=n)dp[i][j][1]=min(dp[i][j-p[i]][0]+i+1,dp[i-1][j][1]);
                dp[i][j][0]=min(dp[i][j-p[i]][0]+i+1,dp[i-1][j][0]);
            }
        }
        if(dp[k][k][1]==0x3f3f3f3f){
            cout<<"Impossible\n";
            continue;
        }
        for(int i=k,j=k,x=1;i;){
            if(dp[i][j][x]==dp[i-1][j][x])i--;
            else{
                for(int x=1;x<=i;x++)cout<<0;
                if(j!=p[i])cout<<1;
                j-=p[i];
                if(i>=n)x=0;
            }
        }
        cout<<'\n';
        continue;
        taska:;
        // cout<<"qwq ";
        //brute
        ans="";
        for(int i=1;i<=20;i++)ans+='0';
        dfs("");
        if(ans.size()<=15)cout<<ans<<'\n';
        else cout<<"Impossible\n";
    }
    return 0;
}