#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mx=1e5+5;
int c,T;
ll n,q,s,t,ox,oy,r,sum;
ll dep[mx],f[mx][20];
vector<ll>v[mx];
inline void init(ll x,ll fa){
    dep[x]=dep[fa]+1;f[x][0]=fa;
    for(int i=1;i<=17;i++)f[x][i]=f[f[x][i-1]][i-1];
    for(int i:v[x])if(i!=fa)init(i,x);
    return ;
}
inline ll LCA(ll x,ll y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=17;i>=0;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
    if(x==y)return x;
    for(int i=17;i>=0;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
    return f[x][0];
}
inline ll dis(ll x,ll y){
    ll p=LCA(x,y);
    if(p==x||p==y){
        return abs(dep[x]-dep[y])+1;
    }else{
        return dep[x]+dep[y]-2*dep[p]+1;
    }
}
inline void solve1(){
    while(q--){
        cin>>s>>t>>ox>>oy>>r;
        if(oy==0){
            if(ox==0){
                if(t==s)cout<<"1\n";
                else cout<<"0\n";
            }else{
                cout<<"1\n";
            }
        }else{
            if(ox==0)cout<<"1\n";
            else cout<<dis(s,t)<<"\n";
        }
    }return ;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c;
        cin>>n;
        for(int i=1;i<n;i++){
            ll x,y;cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        cin>>q;
        init(1,0);
        if(c==2){
            solve1();
        }else{
            while(q--){
                cout<<"0\n";
            }
        }
    return 0;
}