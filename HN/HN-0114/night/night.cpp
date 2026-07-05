#include<bits/stdc++.h>
using namespace std;
int C,t,n,m,a[1000],b[1000];
bool dp[500][500][2];
int mian(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(C==3||m==0){
        int sum=0;
        for(int i=1;i<=n;i++)sum^=a[i];
        if(sum==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1"<<" \n"[i==n-m];
        }
        else cout<<"No\n";
        return 0;
    }
    else if(C>=7&&C<=11){
        for(int i=0;i<=n;i++)for(int j=0;j<=m;j++)dp[i][j][0]=dp[i][j][1]=0;
        for(int i=1;i<=n;i++)a[i]^=a[i-1];
        dp[3][3][1]=1;
        for(int i=4;i<=n;i++)
            for(int j=1;j<=m;j++)
                for(int k=i-1;k>=3;k-=3){
                    if((a[i]^a[k])==b[j])
                        dp[i][j][k==i-1]=dp[i][j][k==i-1]||dp[k][j-1][1],
                        dp[i][j][0]=dp[i][j][0]||(dp[k][j-1][0]&&k!=i-1);
                    //cout<<i<<" "<<j<<" "<<k<<"\n";
                }
        if(dp[n][m][0]||dp[n][m][1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1"<<" \n"[i==n-m];
        }
        else cout<<"No\n";
        return 0;
    }
    return 0;
}
int main(){
    #ifndef vgnrignbgbnibtngvingvbdgbniv
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    #endif
    cin>>C>>t;
    while(t--)mian();
    return 0;
}
/*
a1 a2 ··· an
LR:
a3 ··· an a1^a2
a1^a2^an a3 ··· a{n-1}
RL:
a{n-1}^an a1 ··· a{n-2}
a2 ··· a{n-2} a{n-1}^an^a1
LLR:
a3 ··· an a1^a2
a5 ··· an a1^a2 a3^a4
a1^a2^a3^a4 a5 ··· an
*/