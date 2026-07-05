//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int Mod=998244353,N=5005;
vector<int> t[N];
int n,u,v;
ll f[N],res[N],anso;
ll ny(ll x){
    ll m=Mod-2,ans=1;
    while(m){
        if(m%2) ans*=x;
        m/=2;
        x*=x;
        ans%=Mod;
        x%=Mod;
    }
    return ans;
}
void dfs1(int x,int fa){
    ll sum=0;
    for(int i=0;i<t[x].size();++i){
        if(t[x][i]==fa) continue;
        dfs1(t[x][i],x);
        sum+=f[t[x][i]];
        sum%=Mod;
    }
    if(sum==0){
        f[x]=1;
        return ;
    }
    f[x]=1;
    sum=ny(sum);
    for(int i=0;i<t[x].size();++i){
        if(t[x][i]==fa) continue;
        f[x]+=(((f[t[x][i]]*sum)%Mod)*(f[t[x][i]])%Mod);
        f[x]%=Mod;
    }
    return ;
}
void dfs2(int x,int fa){
    ll sum=0;
    for(int i=0;i<t[x].size();++i){
        if(t[x][i]==fa) continue;
        sum+=f[t[x][i]];
        sum%=Mod;
    }
    ll su=ny(sum);
    for(int i=0;i<t[x].size();++i){
        if(t[x][i]==fa) continue;
        res[t[x][i]]=((res[x]+(((sum-f[t[x][i]])%Mod+Mod)%Mod*su)+Mod))%Mod;
        res[t[x][i]]%=Mod;
        dfs2(t[x][i],x);
    }
    return ;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T,C;
    cin>>C>>T;
    while(T--){
        anso=0;
        cin>>n;
        for(int i=1;i<=n;++i) t[i].clear();
        for(int i=1;i<n;++i){
            cin>>u>>v;
            t[u].push_back(v);
            t[v].push_back(u);
        }
        dfs1(1,0);
        res[1]=0;
        dfs2(1,0);
        for(int i=1;i<=n;++i){
            //cout<<res[i]<<endl;
            anso+=res[i];
            anso%=Mod;
        }
        cout<<anso<<"\n";
    }
    return 0;
}
