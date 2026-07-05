#include<bits/stdc++.h>
#define ll long long
#define rg(x) x.begin(),x.end()
#define eb emplace_back
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
bool __st;
using namespace std;
const int N=1e5+10;
int n,m,s[N],top,fl;
vector<int> va,vb;
void dfs(vector<int> a){
    if(fl) return;
    if(a==vb){
        cout<<"Yes"<<'\n';
        rep(i,1,top) cout<<s[i]<<' ';
        cout<<"\n";
        fl=1;
        return;
    }
    if(a.size()==vb.size()) return;
    auto t=a;
    int m=a.size();
    a[m-2]^=a[m-1];a.pop_back();
    a.insert(a.begin(),a.back());a.pop_back();
    s[++top]=2;dfs(a);
    a=t,top--;
    if(fl) return;
    a[1]^=a[0];a.erase(a.begin());
    a.push_back(a[0]);a.erase(a.begin());
    s[++top]=1,dfs(a);
    top--;
}
void Apeiria(){
    va.clear(),vb.clear();
    cin>>n>>m;
    rep(i,1,n){
        int x;cin>>x;
        va.eb(x);
    }
    rep(i,1,m){
        int x;cin>>x;
        vb.eb(x);
    }
    top=fl=0;
    dfs(va);
    if(!fl) cout<<"No\n";
}
bool __ed;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;cin>>c>>T;
    rep(i,1,T) Apeiria();
    return 0;
}
