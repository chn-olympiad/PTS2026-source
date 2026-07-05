#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,t,n,k,dp[2005][2],p[2005],f[2005][2],g[2005][2];
string s;
bool find(int m){
    for(int i=0;i<(1<<m);i++){
        string t="";
        for(int j=0;j<m;j++){
            if(i&(1<<j)) t+='1';
            else t+='0';
        }
        int cnt=0,fl=0;
        for(int l=0;l<m;l++){
            for(int r=l;r<m;r++){
                if(t.substr(l,r-l+1)<s) cnt++;
                if(t.substr(l,r-l+1)==s) fl=1;
            }
        }
        if(cnt==k&&fl){
            cout<<t<<"\n";return 1;
        }
    }
    return 0;
}
void dfs(ll n,ll b){
    if(!n) return;
    dfs(n-p[f[n][b]],g[n][b]);
    if(n>p[f[n][b]]) cout<<"1";
    while(f[n][b]--) cout<<"0";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;ll fl=0;
        ll fl2=1;memset(dp,0x3f,sizeof(dp));
        for(ll i=0;i<n;i++) fl2&=(s[i]=='0');
        if(fl2){
            for(ll i=1;i<=k;i++){
                p[i]=(i+max(1ll,i-n+2))*(i-max(1ll,i-n+2)+1)/2;
            }
            dp[0][0]=0;
            for(ll i=1;i<=k;i++){
                for(ll j=1;j<=i&&p[j]<=i;j++){
                    for(ll b=0;b<=1;b++){
                        dp[i][b|(j>=n)]=min(dp[i][b|(j>=n)],dp[i-p[j]][b]+j+(i!=p[j]));
                    }
                }
                for(ll j=1;j<=i&&p[j]<=i;j++){
                    for(ll b=0;b<=1;b++){
                        if(dp[i][b|(j>=n)]==dp[i-p[j]][b]+j+(i!=p[j])) f[i][b|(j>=n)]=j,g[i][b|(j>=n)]=b;
                    }
                }
            }
            if(dp[k][1]>1e9) cout<<"Impossible\n";
            else dfs(k,1),cout<<"\n";
        }else{
            for(ll len=1;len<=15;len++){
                if(find(len)){fl=1;break;}
            }
            if(!fl) cout<<"Impossible\n";
        }
    }
    return 0;
}
