#include<bits/stdc++.h>
using namespace std;//I am wyt's doG
#define ll long long
ll test,_,n,m,x,y,sum;
bool flag;
ll a[255],b[255];
deque<ll> dq;
inline void solve(){
    cin>>n>>m;
    for(ll i=1;i<=n;i++) cin>>a[i];
    for(ll i=1;i<=m;i++) cin>>b[i];
    if(m==1){
        sum=0;
        for(ll i=1;i<=n;i++) sum^=a[i];
        if(sum==b[1]){
            cout<<"Yes\n";
            for(ll i=1;i<n;i++) cout<<"1 ";
            cout<<'\n';
        }
        else cout<<"No\n";
    }
    else{
        for(ll i=0;i<1<<n-m;i++){
            dq.clear();
            for(ll j=1;j<=n;j++) dq.push_back(a[j]);
            for(ll j=0;j<n-m;j++){
                if(i>>j&1){
                    x=dq.front();
                    dq.pop_front();
                    y=dq.front();
                    dq.pop_front();
                    dq.push_back(x^y);
                }
                else{
                    x=dq.back();
                    dq.pop_back();
                    y=dq.back();
                    dq.pop_back();
                    dq.push_front(x^y);
                }
            }
            flag=true;
            for(ll j=1;j<=m;j++){
                if(dq.front()!=b[j]){
                    flag=false;
                    break;
                }
                dq.pop_front();
            }
            if(flag){
                cout<<"Yes\n";
                for(ll j=0;j<n-m;j++){
                    if(i>>j&1) cout<<"1 ";
                    else cout<<"2 ";
                }
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
    }
    return;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>test>>_;
    while(_--) solve();
    return 0;
}
