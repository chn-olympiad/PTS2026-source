#include<bits/stdc++.h>
using namespace std;
const int N=255;
int C,T,n,m,a[N],b[N],c[N*3];
void solve1(){
    cin>>n>>m;
    for(int i=1;i<=n;++i)
        cin>>a[i];
    for(int i=1;i<=m;++i)
        cin>>b[i];
    for(int s=0;s<(1<<(n-m));++s){
        int l=n+1,r=n+n,o=1;
        for(int i=1;i<=n;++i)
            c[l+i-1]=a[i];
        for(int i=0;i<(n-m);++i)
            if(s>>i&1)c[--l]=(c[r--]^c[r--]);
            else      c[++r]=(c[l++]^c[l++]);
        for(int i=1;i<=m;++i)
            if(c[l+i-1]!=b[i])o=0;
        if(o){
            cout<<"Yes\n";
            for(int i=0;i<n-m;++i)
                cout<<(s>>i&1)+1<<(i==n-m-1?'\n':' ');
            return;
        }
    }cout<<"No\n";
}void ex(){
    cin>>n>>m;
    int sum=0;
    for(int i=1;i<=n;++i)
        cin>>a[i],sum^=a[i];
    for(int i=1;i<=m;++i)
        cin>>b[i];
    if(sum==b[1]){
        cout<<"Yes\n";
        for(int i=0;i<n-m;++i)
            cout<<1<<(i==n-m-1?'\n':' ');
    }else{
        cout<<"No\n";
    }
}signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    if(C<=2){while(T--)solve1();}
    else if(C==3)ex();
    return 0;
}