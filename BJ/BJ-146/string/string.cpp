#include<bits/stdc++.h>
using namespace std;
#define ll long long
vector<string> v;
struct tries{
    struct node{
        ll cnt;
        ll son[2];
        node(){
            cnt=0;
            son[0]=son[1]=0;
        }
    };
    ll ptot;
    node trie[40005];
    tries(){
        ptot=0;
        fill(trie,trie+40005,node());
    }
    inline void update(const string &q){
        ll p=0;
        for(auto &i:q){
            if(!trie[p].son[i^48]) trie[p].son[i^48]=++ptot;
            p=trie[p].son[i^48];
            trie[p].cnt++;
        }
        return;
    }
    inline void dfs(const ll &u,const string &s){
        for(ll i=1;i<=trie[u].cnt;i++) v.push_back(s);
        if(trie[u].son[0]) dfs(trie[u].son[0],s+'0');
        if(trie[u].son[1]) dfs(trie[u].son[1],s+'1');
        return;
    }
    inline void clear(const ll &u){
        trie[u].cnt=0;
        if(trie[u].son[0]){
            clear(trie[u].son[0]);
            trie[u].son[0]=0;
        }
        if(trie[u].son[1]){
            clear(trie[u].son[1]);
            trie[u].son[1]=0;
        }
        return;
    }
};
ll test,_,n,k,m,x,ans;
ll dp[2005][2005];
string s,t;
tries trie;
inline void solveA(){
    for(ll i=n;i<=15;i++){
        t.resize(i);
        for(ll j=0;j<1<<i;j++){
            for(ll k=0;k<i;k++){
                if(j>>k&1) t[k]='1';
                else t[k]='0';
            }
            for(ll l=0;l<i;l++) trie.update(t.substr(l));
            v.clear();
            trie.dfs(0,string());
            trie.ptot=0;
            trie.clear(0);
            m=lower_bound(v.begin(),v.end(),s)-v.begin();
            if(m<v.size()&&v[m]==s&&m==k){
                cout<<t<<'\n';
                return;
            }
        }
    }
    cout<<"Impossible\n";
    return;
}
inline void solveC(){
    x=k-n*(n+1)/2;
    m=ceil(x*1.0/(n-1))+0.01;
    if(m<=x*1.0/(n-2)){
        x=k-(n-1)*(m-n);
        for(ll i=1;i<=m-n-x;i++) cout<<0;
        for(ll i=1;i<=n+x;i++) cout<<1;
        cout<<'\n';
        return;
    }
    else cout<<"Impossible\n";
    return;
}
inline void solve(){
    cin>>n>>k>>s;
    if(test<=3) solveA();
    //else if(test<=6) solveB();
    //else if(test<=9) solveC();
    else solveA();
    return;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>test>>_;
    while(_--) solve();
    return 0;
}
