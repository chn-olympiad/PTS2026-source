#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i28 __int128
#define ffor(i,j,k) for(ll i=(j);i<=(k);i++)
#define rfor(i,j,k) for(ll i=(k);i>=(j);i--)
#define vec vector
#define que queue
#define prq priroty_queue
#define deq deque
#define pb push_back
#define pob pop_back
#define pf push_front
#define pof pop_front
#define sta stack
#define fi first
#define se second 
#define fr front
#define ba back
#define pii pair<int,int>
#define pll pair<ll, ll>
#define gc getchar_unlocked
#define __ " "
#define Furioso
template<typename T>
void read(T &x){
    x=0;ll f=1;char c=gc();
    while(!isdigit(c)){
        if(c=='-')f=-f;
        c=gc();
    }while(isdigit(c)){
        x=x*10+c-'0';
        c=gc();
    }
    x*=f;
}
template<typename T,typename ...A >
void read(T &x,A &...t){
    read(x);read(t...);
}
const int N = 255;
ll a[N],b[N],n,m;
deq<ll>ans,op;
bool flag = 0;
void dfs(int x){
    if(x == n-m){
        ffor(i,1,m){
            if(b[i]!=ans[i-1]){
                return;
            }
        }
        cout<<"Yes"<<endl;
        ffor(i,1,n-m){
            cout<<op[i-1]<<__;
        }flag=1;cout<<endl;
        return;
    }
    op.pb(1);
    ll a=ans[0],b=ans[1];
    ans.pof();ans.pof();
    ans.pb(a^b);
    dfs(x+1);
    if(flag)return;
    op.pob();
    op.pb(2);
    ans.pob();ans.pf(b);ans.pf(a);
    a=ans[ans.size()-1],b=ans[ans.size()-2];
    ans.pob();ans.pob();
    ans.pf(a^b);
    dfs(x+1);
    ans.pof();
    ans.pb(b);ans.pb(a);
    op.pob();
    
}
void solve(){
    cin>>n>>m;ans.clear();op.clear();flag=0;
    ffor(i,1,n){
        cin>>a[i];
        ans.pb(a[i]);
    }
    ffor(i,1,m){
        cin>>b[i];
    }
    dfs(0);
    if(!flag){
        cout<<"No"<<endl;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        if(c == 3){
            ll x=0;
            ll n,m;cin>>n>>m;
            ffor(i,1,n){
                ll f;cin>>f;
                x^=f;
            }
            ll f;cin>>f;
            if(f == x){
                cout<<"Yes"<<endl;
                ffor(i,1,n-m){
                    cout<<1<<__;
                }cout<<endl;
            }else{
                cout<<"No"<<endl;
            }
        }
        solve();
    }
    return 0;
}