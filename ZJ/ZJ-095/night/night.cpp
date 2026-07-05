#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=333;
ll c,T,n,m,a[N],b[N],tot,d[N];
ll t[N];bool tt;
bool chk(){
    for(int i=1;i<=n;i++) d[n+i]=a[i];
    ll l=n+1,r=n+n;
    for(int i=1;i<=n-m;i++){
        if(t[i]==1) d[r+1]=d[l]^d[l+1],l+=2,r++;
        else d[l-1]=d[r]^d[r-1],r-=2,l--;
    }
    for(int i=1;i<=m;i++)
        if(d[l+i-1]!=b[i]) return 0;
    return 1;
}
void dfs(ll x){
    if(tt) return;
    if(x>n-m){
        if(chk()) tt=1;
        return;
    }
    t[x]=1,dfs(x+1);
    if(tt) return;
    t[x]=2,dfs(x+1);
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(1<=c&&c<=2){
            tt=0;
            dfs(1);
            if(tt){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<t[i]<<" ";
                cout<<"\n";
            }else cout<<"No\n";
        }else if(c==3){
            tot=0;
            for(int i=1;i<=n;i++) tot^=a[i];
            if(tot!=b[1]) cout<<"No\n";
            else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<"1 ";
                cout<<"\n";
            }
        }
    }
    return 0;
}
/*
g++ night.cpp -o t -O2 -fsanitize=undefined
g++ night.cpp -o t -std=gnu++14 -O2 -static
./t
*/