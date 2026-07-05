#include<bits/stdc++.h>
using namespace std;
#define fst first
#define scd second
#define rep(i,s,t) for(ll i=s;i<=t;++i)
#define dep(i,s,t) for(ll i=s;i>=t;--i)
#define endl '\n'
#define pb push_back
#define file(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);

using ll=long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;

const int N=2e5+10;

ll a[N];
void __solve(){
    // string a="00",b="01";
    // cout<<a.find(b);
    // return;
    int n,k;cin>>n>>k;
    string s;cin>>s;
    auto chk=[&](int x){
        int N=(1<<x)-1;
        rep(msk,0,N){
            string t="";
            rep(i,0,x-1){
                if(msk>>i&1) t+='1';
                else t+='0';
            }
            if(t.find(s)!=18446744073709551615ull){
                int cnt=0;
                rep(i,0,t.size()-1){
                    string qwq="";
                    rep(j,i,t.size()-1){
                        qwq+=t[j];
                        if(qwq<s&&qwq!=s) ++cnt;
                    }
                }
                if(cnt==k){
                    cout<<t<<endl;
                    return 1;
                }
            }
        }
        return 0;
    };
    rep(i,n,15) if(chk(i)){
        return;
    }
    cout<<"Impossible\n";
}
int main(){
#ifndef DEBUG
    file(string)
#endif
    int c,t=1;
    cin>>c>>t;
    while(t--) __solve();
    return 0;
}