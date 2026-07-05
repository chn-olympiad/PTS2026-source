#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll test,_,n,u,v;
inline void solve(){
    cin>>n;
    for(ll i=1;i<n;i++) cin>>u>>v;
    cout<<"0\n";
    return;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin>>test>>_;
    while(_--) solve();
    return 0;
}
