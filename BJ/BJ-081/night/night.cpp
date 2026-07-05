#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=255;
ll c,t,n,m,a[N],b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;ll s1=0,s2=0,fl=0;
        for(ll i=1;i<=n;i++) cin>>a[i],s1^=a[i];
        for(ll i=1;i<=m;i++) cin>>b[i],s2^=b[i];
        if(n>16||m>16){
            if(s1==s2){
                cout<<"Yes\n";
                for(ll i=1;i<=n-m;i++) cout<<"1 ";
                cout<<"\n";
            }else cout<<"No\n";
            continue;
        }
        for(ll i=0;i<1<<(n-m);i++){
            deque<ll> q;
            for(ll i=1;i<=n;i++) q.push_back(a[i]);
            for(ll j=0;j<n-m;j++){
                if(!(i&(1<<j))){
                    ll x=q.front();q.pop_front();
                    ll y=q.front();q.pop_front();
                    q.push_back(x^y);
                }else{
                    ll x=q.back();q.pop_back();
                    ll y=q.back();q.pop_back();
                    q.push_front(x^y);
                }
            }ll cnt=0,f=1;
            while(!q.empty()){
                if(b[++cnt]!=q.front()){f=0;break;}
                q.pop_front();
            }
            if(f){
                cout<<"Yes\n";
                for(ll j=0;j<n-m;j++){
                    if(!(i&(1<<j))) cout<<"1 ";
                    else cout<<"2 ";
                }
                cout<<"\n";fl=1;
                break;
            }
        }
        if(!fl) cout<<"No\n";
    }
    return 0;
}
