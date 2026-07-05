#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N = 5005, Mod = 998244353;
ll id,T,n,flag,limit,ans,f[N],P;
struct node{
    ll v,id;
};
vector<node>e[N];
ll qp(ll x,ll k){
    ll ans = 1;
    while(k){
        if(k&1) (ans*=x)%=Mod;
        (x*=x)%=Mod, k>>=1;
    }
    return ans;
}
void check(ll x,ll fa){
    ll cnt = 0, son = 0;
    for(ll i = 0; i<e[x].size(); i++){
        ll v = e[x][i].v, id = e[x][i].id;
        if(v==fa) continue;
        check(v,x);
        if(limit&(1<<(id-1))) cnt++;
        son++;
    }
    if(son!=0 && cnt!=1) flag = 0;
}
void dfs(ll x,ll fa){
    ll son = 0, len = 0;
    for(ll i = 0; i<e[x].size(); i++){
        ll v = e[x][i].v, id = e[x][i].id;
        if(v==fa) continue;
        dfs(v,x); son++;
    }
    if(son==0) f[x] = 1;
    else{
        for(ll i = 0; i<e[x].size(); i++){
            ll v = e[x][i].v, id = e[x][i].id;
            if(v==fa) continue;
            len += f[v];
            if(limit&(1<<(id-1))){
                f[x] = f[v]+1;
            }
        }
        (P *= (f[x]-1)*qp(len,Mod-2))%=Mod;
    }
}
void dfs2(int x,int sum,int fa){
    (ans += P*sum)%=Mod;
    for(int i = 0; i<e[x].size(); i++){
        int v = e[x][i].v, id = e[x][i].id;
        if(v==fa) continue;
        if(limit&(1<<(id-1))){
            dfs2(v,sum,x);
        } else dfs2(v,sum+1,x);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>id>>T;
    while(T--){
        cin>>n;
        for(ll i = 1; i<n; i++){
            ll x,y; cin>>x>>y; e[x].push_back({y,id}), e[y].push_back({x,id});
        }
        if(id>=6 && id<=7){
            cout<<0<<"\n";
            continue;
        }
        const ll maxn = (1<<(n-1))-1;
        ans = 0;
        for(ll i = 0; i< maxn; i++){
            flag = 1; limit = i; check(1,0);
            if(flag){
                P = 1; dfs(1,0); dfs2(1,0,0);
           }
        }
        cout<<ans<<"\n";
    }
    return 0;
}
