#include<bits/stdc++.h>
using namespace std;
char str[205];
int ans[2005];
int C,n,k,s[205],t[205],dp[2005][2005][2],pre[2005][2005][2],val[2005];
map<int,int>mp;
void solve(){
    cin>>n>>k;
    cin>>(str+1);
    for(int i=1;i<=n;i++)s[i]=str[i]-'0';
    if(C<=3){
        for(int len=n;len<=7;len++){
            for(int S=0;S<(1<<len);S++){
                for(int i=0;i<len;i++)t[i+1]=(S>>i)&1;
                int cnt=0,fl=0;
                for(int l=1;l<=len;l++){
                    bool f=1;
                    for(int i=0;l+i<=len;i++){
                        int r=l+i;
                        if(i<n&&f&&t[r]>s[i+1])break;
                        if(i<n&&s[i+1]!=t[r])f=0;
                        if(i==n-1&&f){
                            fl=1;
                            break;
                        }
                        cnt++;
                    }
                }
                if(fl&&cnt==k){
                    for(int i=1;i<=len;i++)cout<<t[i];
                    cout<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
        return;
    }
    if(n==1){
        cout<<"Impossible\n";
        return ;
    }
    memset(dp,0x3f,sizeof(dp));
    memset(pre,0,sizeof(pre));
    // mp.clear();
    for(int i=1;i<=k;i++){
        if(i<n)val[i]=i*(i+1)/2;
        else val[i]=(n-1)*(i-n+1)+n*(n-1)/2;
        // mp[val[i]]=i;
    }
    // cout<<val[335]<<endl;
    // cout<<"val8:"<<val[8]<<" "<<(6*(8-7+1)+())<<endl;
    dp[0][0][0]=0;
    for(int i=1;i<=k;i++){
    // cout<<"***"<<i<<endl;
        for(int j=0;j<val[i]&&j<=k;j++){
            dp[i][j][0]=dp[i-1][j][0];
            pre[i][j][0]=j<<1;
            dp[i][j][1]=dp[i-1][j][1];
            pre[i][j][1]=j<<1|1;
        }
        // if(i==336)cout<<"**"<<endl;
        // if(i==335)cout<<"**"<<endl;
        for(int j=val[i];j<=k;j++){
            if(i>=n){
                // if(i==335)cout<<"**"<<val[i]<<" "<<j-val[i]<<endl;
                dp[i][j][0]=dp[i-1][j][0];
                pre[i][j][0]=j<<1;
                int D1=dp[i-1][j-val[i]][1]+i+1,D0=dp[i-1][j-val[i]][0]+i+1;
                if(dp[i-1][j][1]<D1&&dp[i-1][j][1]<D0){
                    dp[i][j][1]=dp[i-1][j][1];
                    pre[i][j][1]=j<<1|1;
                }
                else if(D1<D0){
                    dp[i][j][1]=D1;
                    pre[i][j][1]=(j-val[i])<<1|1;
                }
                else{
                    dp[i][j][1]=D0;
                    pre[i][j][1]=(j-val[i])<<1;
                    // if(i==335)cout<<i<<","<<j<<"*"<<endl;
                }
            }
            else{
                int D0=dp[i-1][j-val[i]][0]+i+1;
                if(dp[i-1][j][0]<D0){
                    dp[i][j][0]=dp[i-1][j][0];
                    pre[i][j][0]=j<<1;
                }
                else {
                    dp[i][j][0]=D0;
                    pre[i][j][0]=(j-val[i])<<1;
                }
            }
        }
    }
    if(dp[k][k][1]==0x3f3f3f3f)cout<<"Impossible\n";
    else{
        // cout<<dp[k][k][1]<<'\n';
        int nw=k,E=1,id=0;
        for(int i=k;i>=1;i--){
            int nd=pre[i][nw][E];
            int ne=nd&1;nd>>=1;
            // cout<<"dp["<<i<<"]["<<nw<<"]["<<E<<"]<-dp["<<i-1<<"]["<<nd<<"]["<<ne<<"]\n";
            if(nd==nw)continue;
            // cout<<"**"<<nw-nd<<" "<<i<<endl;
            for(int j=0;j<i;j++)ans[++id]=0;
            ans[++id]=1;
            E=ne,nw=nd;
        }
        for(int i=id-1;i>0;i--)cout<<ans[i];
        cout<<'\n';
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;cin>>C>>T;
    while(T--)solve();
}