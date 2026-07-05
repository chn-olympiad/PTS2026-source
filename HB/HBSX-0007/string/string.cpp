#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;

namespace Rewrite{
    int n,m,N;
    string s,ans;
    int dp[55][2005],v[55],w[55];
    pair<int,int> fr[55][2005];
    int fd=0;
    void dfs(int x){
        if(x==0){
            int v1=0,c1=0;
            for(int i=1;i<=N;i++){
                for(int j=i,k=1;k<=n&&j<=N;j++,k++){
                    if(ans[j]<s[k]){
                        c1+=N-j+1;
                        break;
                    }
                    else if(ans[j]>s[k])break;
                    if(k==n){
                        v1=1;
                        break;
                    }
                    else c1++;
                }
            }
            // cout<<ans<<" "<<v1<<" "<<c1<<endl;
            if(v1&&c1==m){
                fd=1;
            }
            return;
        }
        ans[x]='0';
        dfs(x-1);
        if(fd)return;
        ans[x]='1';
        dfs(x-1);
    }
    void Nakatsu_Shizuru(int C){
        cin>>n>>m;
        cin>>s;
        // s="";
        // for(int i=1;i<=n;i++){
        //     s[i]+='0';
        // }
        if(C<=3){
            s=" "+s;
            ans="jason331akioijason331akioi";
            for(int i=n;i<=15;i++){
                fd=0;N=i;
                dfs(i);
                if(fd){
                    for(int j=1;j<=i;j++)
                    cout<<ans[j];
                    cout<<endl;
                    break;
                }
            }
            if(!fd)
            puts("Impossible");
        }
        else if(C>=4&&C<=6){
        // s="";
        // for(int i=1;i<=n;i++){
        //     s[i]+='0';
        // }
            memset(dp,0x3f,sizeof(dp));
            dp[0][0]=0;
            ans=s;
            m-=n*(n+1)/2-1;
            if(m<0){
                puts("Impossible");
                return;
            }
            for(int i=1;i<n;i++){
                w[i]=i+1;
                v[i]=i*(i+1)/2;
            }
            w[n]=1;
            v[n]=n-1;
            for(int i=1;i<=n;i++){
                for(int j=0;j<=m;j++){
                    dp[i][j]=dp[i-1][j];
                    fr[i][j]={i-1,j};
                }
                for(int j=v[i];j<=m;j++){
                    int cst=dp[i][j-v[i]]+w[i];
                    if(cst<dp[i][j]){
                        dp[i][j]=cst;
                        fr[i][j]={i,j-v[i]};
                    }
                }
            }
            pair<int,int>np={n,m};
            while(np.first!=0){
                pair<int,int>nxt=fr[np.first][np.second];
                if(nxt.first==np.first){
                    // cout<<dp[np.first][np.second]<<" ";
                    if(np.first==n)ans+='0';
                    else{
                        ans+='1';
                        for(int i=1;i<=np.first;i++)ans+='0';
                    }
                }
                np=nxt;
            }
            cout<<ans<<endl;
        }
        return;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T=1,C;
    cin>>C>>T;
    while(T--){
        Rewrite::Nakatsu_Shizuru(C);
    }
    return 0;
}
/*
0 15
1 20
2 20
3 20
4 20
5 20
6 20
7 20
8 20
9 20
10 20
11 20
12 20
13 20
14 20
15 20

*/