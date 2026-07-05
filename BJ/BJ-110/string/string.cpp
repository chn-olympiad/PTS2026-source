#include <bits/stdc++.h>
using namespace std;
int dp[2010],lst[2010],val[2010];
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t; cin>>c>>t;
    if (c<=3){
        while (t--){
            int n,m; cin>>n>>m;
            string S,ans="Impossible"; cin>>S;
            for (int i=15; i>=1; i--){
                for (int sta=0; sta<(1<<i); sta++){
                    bool ok=0; int cnt=0;
                    string tmp;
                    for (int j=1; j<=i; j++){
                        if (sta&(1<<j-1)) tmp+="1";
                        else tmp+="0";
                    }
                    for (int s=0; s<i; s++){
                        for (int l=1; l<=i-s; l++){
                            if (tmp.substr(s,l)<S) cnt++;
                            if (tmp.substr(s,l)==S) ok=1;
                        }
                    }
                    if (ok&&cnt==m) ans=tmp;
                }
            }
            cout<<ans<<"\n";
        }
        return 0;
    }
    if (c<=6){
        while (t--){
            int n,m; cin>>n>>m;
            string s; cin>>s;
            if (n*(n+1)/2-1>m||n==1){
                cout<<"Impossible\n";
                continue;
            }
            int cnt=1,sum=0,tot=0;
            while (sum+cnt<=m){
                sum+=cnt; cnt=min(cnt+1,n-1);
                val[++tot]=sum;
            }
            memset(dp,0x3f,sizeof(dp)); dp[0]=0;
            for (int i=1; i<=n; i++){
                int cnt=val[i];
                for (int j=cnt; j<=m; j++){
                    if (dp[j-cnt]+(i+1)<dp[j]){
                        dp[j]=dp[j-cnt]+(i+1);
                        lst[j]=i;
                    }
                }
            }
            int mm=m,need=0;
            for (int i=1; i<=tot; i++){
                if (i+dp[m-val[i]]<need+dp[mm]){
                    need=i; mm=m-val[i];
                }
            }
            for (int i=1; i<=need; i++) cout<<"0";
            int now=mm;
            while (now){
                int i=lst[now];
                cout<<"1";
                for (int j=1; j<=i; j++) cout<<"0";
                now-=val[i];
            }
            cout<<"\n";
        }
    }
}
