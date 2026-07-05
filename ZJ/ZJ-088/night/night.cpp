#include<bits/stdc++.h>
using namespace std;
int C,T,n,m,a[505],b[505],c[1005],mark[505];
bool fl=0;
void solve(int p,int l,int r){
    if(p>n-m){
        int f=0;
        for(int i=l;i<=r;i++)if(c[i]!=b[i-l+1])f=1;
        // for(int i=l;i<=r;i++)cout<<c[i]<<' ';cout<<endl;
        if(f)return;
        fl=1;
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++)cout<<mark[i]<<' ';cout<<endl;
        return;
    }
    int tmp=c[r+1];
    mark[p]=1;c[r+1]=c[l]^c[l+1];
    solve(p+1,l+2,r+1);c[r+1]=tmp;
    if(fl)return;tmp=c[l-1];
    mark[p]=2;c[l-1]=c[r]^c[r-1];
    solve(p+1,l-1,r-2);
    c[l-1]=tmp;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    for(int t=1;t<=T;t++){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int j=1;j<=m;j++)cin>>b[j];
        for(int i=500;i<=500+n-1;i++)c[i]=a[i-500+1];
        fl=0;
        solve(1,500,500+n-1);
        if(!fl)cout<<"No"<<endl;
    }
    return 0;
}
/*
g++ night/night.cpp -o a -std=c++14 -O2 -static
./a < day1/night/night1.in > 1.out
diff 1.out day1/night/night1.ans -Bb
0 1
3 2
3 4 2
6 3

*/
