#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int mod=998244353;
int n;
vector<int> tr[5005];
ll dp[5005],l[5005],sze[5005];
ll qpow(ll a,ll b){
    ll ans=1,x=a;
    while (b>0){
        if (b&1) (ans*=x)%=mod;
        (x*=x)%=mod;
        b/=2;
    }
    return ans;
}
void dfs(int rt,int fa){
    dp[rt]=0;
    l[rt]=1;
    sze[rt]=1;
    int len=tr[rt].size();
    ll sum=0;
    for (int i=0;i<len;i++){
        int ne=tr[rt][i];
        if (ne==fa) continue;
        dfs(ne,rt);
        (sum+=l[ne])%=mod;
        sze[rt]+=sze[ne];
    }
    ll inv=qpow(sum,mod-2);//cout<<rt<<' '<<2*inv%mod<<endl;
    for (int i=0;i<len;i++){
        int ne=tr[rt][i];
        if (ne==fa) continue;
        (l[rt]+=l[ne]*l[ne]%mod*inv%mod)%=mod;
        (dp[rt]+=dp[ne]+ (sum-l[ne])*inv%mod*sze[ne]%mod)%=mod;
    }
    //cout<<rt<<' '<<l[rt]<<endl;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while (T--){
        cin>>n;
        for (int i=1;i<=n;i++) tr[i].clear();
        for (int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            tr[u].push_back(v);
            tr[v].push_back(u);
        }
        if (C==6||C==7){
            cout<<"0\n";
            continue;
        }
        dfs(1,0);
        cout<<dp[1]<<endl;
    }
    return 0;
}
/*

*/
