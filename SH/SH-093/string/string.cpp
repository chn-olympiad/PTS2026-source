#include<bits/stdc++.h>
#define N 5002
#define INF 1000000007
using namespace std;
typedef long long ll;
ll c,T,n,k,L,t[N],dp[N][2],f[N];
string s;
bool got=0;
void dfs2(ll x,ll l){
    if(got)return;
    if(x>l){
        ll cnt=0;
        for(ll i=L-n-l+1;i<=L-l;++i)t[i]=s[i-L+n+l-1]-'0';
        /*
        for(ll i=1;i<=L;++i)cout<<t[i];
        cout<<'\n';
        cout<<s<<' '<<s[0]-'0'<<'\n';
        */
        for(ll i=1;i<=L;++i){
            for(ll j=i;j<=L;++j){
                if(j-i+1<n){
                    bool eq=1,les=1;
                    for(ll m=i;m<=j;++m){
                        if(t[m]<s[m-i]-'0'){
                            eq=0;
                            break;
                        }else if(t[m]>s[m-i]-'0'){
                            eq=0;
                            les=0;
                            break;
                        }
                    }
                    //cout<<"Equal? "<<eq<<'\n';
                    //cout<<"Less? "<<les<<'\n';
                    if(eq)++cnt;
                    else if(les)++cnt;
                    else break;
                }else{
                    bool eq=1,les=1;
                    for(ll m=i;m<=i+n-1;++m){
                        if(t[m]<s[m-i]-'0'){
                            eq=0;
                            break;
                        }else if(t[m]>s[m-i]-'0'){
                            eq=0;
                            les=0;
                            break;
                        }
                    }
                    if(eq)break;
                    else if(les)++cnt;
                    else break;
                }
            }
        }
        if(cnt==k){
            for(ll i=1;i<=L;++i)cout<<t[i];
            cout<<'\n';
            got=1;
        }
        return;
    }
    t[x+L-l]=0;
    dfs2(x+1,l);
    t[x+L-l]=1;
    dfs2(x+1,l);
}
void dfs(ll x,ll l){
    if(x>l){
        dfs2(1,L-n-l);
        return;
    }
    t[x]=0;
    dfs(x+1,l);
    t[x]=1;
    dfs(x+1,l);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for(ll i=1;i<N;++i)f[i]=i*(i+1)/2;
    cin>>c>>T;
    while(T--){
        cin>>n>>k>>s;
        got=0;
        if(c<4){
            for(L=n;L<=15;++L){
                for(ll i=0;i<=L-n;++i){
                    dfs(1,i);
                    if(got)break;
                }
                if(got)break;
            }
            if(!got)cout<<"Impossible\n";
        }else if(c>3&&c<7){
            // 对于一个长度为 x 的串，其子串数（不计入空串）为 x + x - 1 + ... + 1 = x(x+1) / 2
            // 当 x < n 时，可贡献 x(x+1)/2
            // 当 x >= n 时，x + x - 1 + ... + x - n + 2 = (n-1)(2x-n+2)/2
            for(ll i=1;i<=k;++i){
                dp[i][0]=INF;
                for(ll j=1;j<n&&i>=f[j];++j)
                    if(dp[i][0]>dp[i-f[j]][0]+j+1){
                        dp[i][1]=j;
                        dp[i][0]=dp[i-f[j]][0]+j+1;
                    }
                // cout<<"dp["<<i<<"][1]="<<dp[i][1]<<'\n';
            }
            ll ans=INF,len=INF;
            for(ll i=n;(n-1)*(2*i-n+2)<=2*k;++i){
                cout<<(n-1)*(2*i-n+2)/2<<'\n';
                if(ans>i+dp[k-(n-1)*(2*i-n+2)/2][0]){
                    ans=i+dp[k-(n-1)*(2*i-n+2)/2][0];
                    len=i;
                }
            }
            if(len==INF){
                cout<<"Impossible\n";
                continue;
            }
            for(ll i=1;i<=len;++i)cout<<'0';
            for(ll i=k-(n-1)*(2*len-n+2)/2;i;i-=f[dp[i][1]]){
                cout<<'1';
                for(ll j=1;j<=dp[i][1];++j)cout<<'0';
            }
        }
    }
    return 0;
}
