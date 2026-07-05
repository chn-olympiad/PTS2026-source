#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=260;
ll n,m;
ll a[N],b[N];
namespace sl1{
    deque<ll> rda,rdb;
    vector<ll> ans;
    ll ok;
    void dfs(deque<ll> &d){
        if(d.size()==rdb.size()){
            // for(ll&x:d) cout<<x<<' '; cout<<endl;
            // for(ll&x:rdb) cout<<x<<' '; cout<<endl;
            
            if(d==rdb){
                ok=1;
            }
            return;
        }
        ll u,v;
        u=d.front(); d.pop_front();
        v=d.front(); d.pop_front();
        d.push_back(u^v);
        ans.push_back(1);
        dfs(d);
        if(ok) return;
        ans.pop_back();
        d.pop_back();
        d.push_front(v);
        d.push_front(u);

        u=d.back(); d.pop_back();
        v=d.back(); d.pop_back();
        d.push_front(u^v);
        ans.push_back(2);
        dfs(d);
        if(ok) return;
        ans.pop_back();
        d.pop_front();
        d.push_back(v);
        d.push_back(u);
    }
    void Main(){
        cin>>n>>m; ans.clear(); ok=0;
        rda.clear(); rdb.clear();
        for(ll i=0;i<n;i++){
            ll u;cin>>u;
            rda.push_back(u);
        }
        for(ll i=0;i<m;i++){
            ll u;cin>>u;
            rdb.push_back(u);
        }
        // for(ll&x:rda) cout<<x<<' '; cout<<endl;
        // for(ll&x:rdb) cout<<x<<' '; cout<<endl;
        dfs(rda);
        if(ok){
            cout<<"Yes\n";
            for(ll i=0;i<n-m;i++){
                cout<<ans[i]<<' ';
            }
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
    }
}
namespace sl2{
    void Main(){
        ll s1=0,s2;
        cin>>n>>m;
        for(ll i=1;i<=n;i++){
            cin>>a[i];
            s1^=a[i];
        }
        cin>>s2;
        if(s1==s2){
            cout<<"Yes\n";
            for(ll i=1;i<n;i++){
                cout<<"1 ";
            }
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
    }
}
namespace sl3{
    ll s;
    void Main(){
        cin>>n>>m; s=0;
        for(ll i=1;i<=n;i++){
            cin>>a[i];
            s^=a[i];
        }
        for(ll i=1;i<=m;i++){
            cin>>b[i];
            s^=b[i];
        }
        if(s==0){
            cout<<"Yes\n";
            for(ll i=1;i<=n-m;i++){
                cout<<"1 ";
            }
            cout<<"\n";
        }else{
            cout<<"No\n";
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0); cout.tie(0); ios::sync_with_stdio(0);
    ll C,T; cin>>C>>T;
    for(ll TT=1;TT<=T;TT++){
        // cerr<<TT<<endl;
        if(C<=2) {
            sl1::Main();
        }else if(C==3){
            sl2::Main();
        }else{
            sl3::Main();
        }
    }
    // cerr<<clock()<<endl;
    return 0;
}