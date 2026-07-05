#include<bits/stdc++.h>
using namespace std;
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define int long long
const int num=1100000;
int n,m,a[num],b[num];
int c[num];
bool dfs(int dep,int l,int r){
    // cout<<dep<<' '<<l<<' '<<r<<endl;
    // F(i,l,r)cout<<a[i]<<' ';
    // cout<<endl;
    if(dep==n-m){
        F(i,0,m-1)if(a[l+i]!=b[1+i])return 0;
        return 1;
    }
    dep++;
    c[dep]=1;
    int x=a[l],y=a[l+1];
    a[r+1]=x^y;
    bool res=dfs(dep,l+2,r+1);
    if(res)return 1;
    a[l]=x,a[l+1]=y;
    c[dep]=2;    
    x=a[r];y=a[r-1];
    a[l-1]=x^y;
    res=dfs(dep,l-1,r-2);
    if(res)return 1;
    a[r-1]=y;
    a[r]=x;
    return 0;
}
void solveA(){
    int L=10000;
    F(i,L,L+n-1)cin>>a[i];
    F(i,1,m)cin>>b[i];
    if(dfs(0,L,L+n-1)){
        cout<<"Yes\n";
        F(i,1,n-m)cout<<c[i]<<' ';
        cout<<'\n';
    }
    else cout<<"No\n";
}
void solveB(){
    int sa=0,sb=0;
    F(i,1,n)cin>>a[i];
    F(i,1,m)cin>>b[i];
    F(i,1,n)sa^=a[i];
    F(i,1,m)sb^=b[i];
    if(sa==sb){
        cout<<"Yes\n";
        F(i,1,n-m)cout<<1<<' ';
        cout<<'\n';
    }
    else cout<<"No\n";
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--){
        cin>>n>>m;
        if(C<=2)solveA();
        else solveB();
    }
    
}