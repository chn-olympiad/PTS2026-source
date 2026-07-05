#include <bits/stdc++.h>
// #define int long long
using namespace std;
int n,m,a[20],b[20];
string s;
int dp[405],pr[405];
void solve(int cc){
    cin>>n>>m>>s;
    bool fl=1;
    for(int i=0;i<s.size();i++)if(s[i]=='1')fl=0;
    if(cc<=3){
        for(int i=0;i<n;i++)a[i]=s[i]-'0';
        int ans=16;
        int res=0;
        for(int len=n;len<=15;len++){
            if(len*(len+1)/2<m)continue;
            for(int i=0;i<(1<<len);i++){
                for(int j=0;j<len;j++)b[j]=i>>j&1;
                bool fl=0;
                for(int j=0;j<len;j++){
                    if(j+n-1>=len)break;
                    fl=1;
                    for(int k=0;k<n;k++)if(a[k]!=b[j+k]){
                        fl=0;
                        break;
                    }
                    if(fl)break;
                }
                if(!fl)continue;
                int tot=0;
                for(int j=0;j<len;j++){
                    for(int k=j;k-j+1<=n&&k<len;k++){
                        if(a[k-j]<b[k]){
                            break;
                        }
                        if(a[k-j]>b[k]){
                            tot+=len-k;
                            break;
                        }
                        if(k-j+1<n)tot++;
                        if(tot>m)break;
                    }
                    if(tot>m)break;
                }
                // for(int i=0;i<len;i++)cout<<b[i];
                // cout<<" "<<tot<<'\n';
                if(tot==m){
                    for(int i=0;i<len;i++)cout<<b[i];
                    cout<<'\n';
                    return ;
                }
            }
        }
        cout<<"Impossible\n";
        return ;
    }
    int tmp=n*(n+1)/2-1;
    if(tmp>m){
        cout<<"Impossible\n";
        return ;
    }
    if(tmp==m){
        cout<<s<<'\n';
        return ;
    }
    m-=tmp;
    int len=n;
    // cout<<m<<'\n';
    while(m-n+1>=2*n){
        if(min(len+1,n-1)<=m)s+="0",m-=min(len+1,n-1),len++;
        else s+="1",len=0;
    }
    // cout<<m<<' '<<(int)s.size()<<'\n';
    for(int i=0;i<=m;i++)dp[i]=m*3,pr[i]=0;
    dp[0]=0;
    for(int i=1;i<=m;i++){
        for(int j=1;j*(j+1)/2-(j==n)<=i&&j<=n;j++){
            int x=j*(j+1)/2-(j==n);
            dp[i]=min(dp[i],dp[i-x]+j+1);
            if(dp[i-x]+j+1==dp[i])pr[i]=j;
        }
    }
    int mi=m*3;
    for(int i=0;i*(n-1)<=m;i++)mi=min(mi,i+dp[m-i*(n-1)]);
    for(int i=0;i*(n-1)<=m;i++)if(mi==i+dp[m-i*(n-1)]){
        for(int j=1;j<=i;j++)s+='0';
        int t=m-i*(n-1);
        while(t){
            int v=pr[t];
            s+='1';
            for(int j=1;j<=v;j++)s+='0';
            t-=v*(v+1)/2-(v==n);
        }
        cout<<s<<'\n';
        return ;
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int id,tc;
    cin>>id>>tc;
    while(tc--)solve(id);
    return 0;
}