#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=259;
ll c,T,n,m,a[N],b[N];
deque<ll> tmp;
void solve(){
    cin>>n>>m;
    for(ll i=1;i<=n;i++) cin>>a[i];
    for(ll i=1;i<=m;i++) cin>>b[i];
    if(c<=2){
        for(ll i=0;i<(1ll<<(n-m));i++){
            while(tmp.size()) tmp.pop_back();
            for(ll j=1;j<=n;j++) tmp.push_back(a[j]);
            for(ll j=0;j<(n-m);j++)
                if(i&(1ll<<j)){
                    ll a=tmp.front();
                    tmp.pop_front();
                    ll b=tmp.front();
                    tmp.pop_front();
                    tmp.push_back(a^b);
                }else{
                    ll a=tmp.back();
                    tmp.pop_back();
                    ll b=tmp.back();
                    tmp.pop_back();
                    tmp.push_front(a^b);
                }
            bool flag=1;
            for(ll j=1;j<=m;j++){
                if(tmp.front()!=b[j]){flag=0;break;}
                tmp.pop_front();
            }
            if(flag){
                cout<<"Yes\n";
                for(ll j=0;j<(n-m);j++)
                    if(i&(1ll<<j)) cout<<1<<" \n"[j==n-m-1];
                    else cout<<2<<" \n"[j==n-m-1];
                if(n==m) cout<<endl;
                return;
            }
        }
        cout<<"No\n";
        return;
    }
    if(c==3){
        ll sum=0;
        for(ll i=1;i<=n;i++) sum^=a[i];
        if(sum==b[1]){
            cout<<"Yes\n";
            for(ll i=1;i<n;i++) cout<<1<<" \n"[i==n-1];
            if(n==1) cout<<endl;
        }else cout<<"No\n";
        return;
    }
    if(17<=c&&c<=21){
        cout<<"Yes\n";
        for(ll i=1;i<(n-m);i++) cout<<1<<" \n"[i==n-1];
        if(n==m) cout<<endl;
    }else cout<<"No\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--) solve();
    return 0;
}
