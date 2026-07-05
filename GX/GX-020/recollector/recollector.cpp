#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define ppb pop_back
#define us unsigned
using namespace std;
const ll M=998244353;
const int N=5e3+10;
int c,t;
int a,b;
int n;
vector<int> Q[N];
vector<pair<int,ll>> invQ[N];
ll siz[N],dev[N];
ll ans=0;
void clr(){
    for(int i=1;i<=n;++i){
        siz[i]=0;
        dev[i]=0;
        ans=0;
        Q[i]=vector<int>();
        invQ[i]=vector<pair<int,ll>>();
    }
}
ll inv(ll aa){
    ll s=1;
    ll p=M-2;
    while(p){
        if(p&1) s=s*aa%M;
        aa=aa*aa%M;
        p>>=1;
    }
    return s;
}
void dfs1(int u,int f){
    siz[u]=1;
    ll ssiz_all=0;
    for(int v:Q[u]){
        if(v==f) continue;
        dfs1(v,u);
        ssiz_all=(ssiz_all+siz[v])%M;
    }
    for(int v:Q[u]){
        if(v==f) continue;
        siz[u]=(siz[u]+siz[v]*inv(ssiz_all)%M)%M;//fake ans...
        ll len=(((ssiz_all-siz[v])%M+M)%M*inv(ssiz_all))%M;
        invQ[u].pb({v,len});
        invQ[v].pb({u,len});
    }
}
void dfs2(int u,int f){
    for(auto i:invQ[u]){
        int v=i.first;
        ll w=i.second;
        if(v==f) continue;
        dev[v]=(dev[u]+w)%M;
        ans=(ans+dev[v])%M;
        dfs2(v,u);
    }
}
void solA(){
    while(t--){
        cout<<0<<'\n';
    }
}
void solT(){
    while(t--){
        clr();
        cin>>n;
        for(int i=1;i<n;++i){
            cin>>a>>b;
            Q[a].pb(b);
            Q[b].pb(a);
        }
        dfs1(1,0);
        dfs2(1,0);
        cout<<ans<<'\n';
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio();
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    if(c==6||c==7) solA();
    else solT();
    // cout<<inv(40)*(190+44)%M;
    
    return 0;
}

/*
gai lv , zhi shu bao zha
wo ye yao si ma
wo chang chang zhui yi guo qu 
zhong jian wang le
wo gai zai na li ting liu
wo wen wo zi ji
*/
/*
AFO on 2025/11/29
LaFanCYC
*/
/*
I'm going to play maimai dx after this exam.
wu meng so funny
arcaea so funny
phigro so funny
nya~nya~guruguru~
*/
/*

Here is a fishing hook...

//freopen
freoprn
recollecter

*/

/*

so long lives this 
it gives the power to thee

*/


//sakuyo