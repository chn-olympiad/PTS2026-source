#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define pob pop_back
#define beg begin
#define all(x) beg(x),end(x)
#define allt(x,y,z) beg(x)+y,beg(x)+z
#define ef emplace_front
#define pf push_front
#define pof pop_front
#define rep(x,y,z) for(int x=(y);x<=(z);x++)
#define per(x,y,z) for(int x=(y);x>=(z);x--)
#define ull unsigned long long
int C,_;
#define N 255
namespace sub1{
    bool check(){
        return C<=2;
    }
    int n,m;
    int l,r;
    int a[N];
    int b[N];
    vi v;
    bool fl;
    void dfs(int x){
        if(fl) return;
        // cerr<<"V:";for(int i:v) cerr<<i<<" ";cerr<<",a=[";rep(i,l,r) cerr<<a[i]<<",";cerr<<"\n";
        if(x==n-m){
            rep(i,l,r){
                if(b[i-l+1]!=a[i]) return;
            }
            cout<<"Yes\n";
            for(int i:v) cout<<i<<" ";
            cout<<"\n";
            fl=1;
            return;
        }
        v.eb(1);
        int ar1=a[r+1];
        a[r+1]=a[l]^a[l+1];
        l+=2;
        r++;
        dfs(x+1);
        a[r+1]=ar1;
        v.back()=2;
        r--;
        l-=2;
        int al1=a[l-1];
        a[l-1]=a[r]^a[r-1];
        l--;
        r-=2;
        dfs(x+1);
        a[l-1]=al1;
        v.pop_back();
        l++;
        r+=2;
    }
    void solve(){
        for(;_--;){
            cin>>n>>m;
            fl=0;
            rep(i,n+1,2*n) cin>>a[i];
            v.clear();
            l=n+1;
            r=2*n;
            rep(i,1,m) cin>>b[i];
            dfs(0);
            if(!fl){
                cout<<"No\n";
            }
        }
    }
}
namespace sub2{
    bool check(){
        return C==3;
    }
    void solve(){
        for(;_--;){
            int n,m;
            cin>>n>>m;
            vi a(n+3);
            int b;
            rep(i,1,n) cin>>a[i];
            cin>>b;
            rep(i,1,n) b^=a[i];
            if(b){
                cout<<"No\n";
            }else{
                cout<<"Yes\n";
                rep(i,1,n-1) cout<<"1 ";
                cout<<"\n";
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>_;
    if(sub1::check()) sub1::solve();
    else if(sub2::check()) sub2::solve();
}
/*
1 1
6 1
1 2 3 4 5 6
0
*/
