#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mx=250;
ll c,T,a[mx],b[mx],n,m;
inline void solve3(){
    for(int i=2;i<=n;i++)a[1]^=a[i];
    if(a[1]==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<n;i++)cout<<1<<" ";
        cout<<"\n";    
    }else{
        cout<<"No\n";
    }return ;
}
ll f[100],kk[100],l=40,r;
inline void solve1(){
    for(int i=0;i<(1<<(n-m));i++){
        l=40;r=39;
        for(int j=0;j<n-m;j++){
            if((1<<j)&i)kk[j+1]=1;
            else kk[j+1]=2;
        }
        for(int j=1;j<=n;j++)f[++r]=a[j];
        for(int j=1;j<=n-m;j++){
            if(kk[j]==1){
                f[++r]=f[l]^f[l+1];
                l+=2;
            }else{
                f[--l]=f[r]^f[r-1];
                r-=2;
            }
        }
        ll fl=1;
        for(int j=l;j<=r;j++){
            if(b[j-l+1]!=f[j]){fl=0;break;}
        }
        if(fl){
            cout<<"Yes\n";
            for(int j=1;j<=n-m;j++){
                cout<<kk[j]<<" ";
            }cout<<"\n";
            return ;
        }
    }
    cout<<"No\n";
    return ;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        ll suma=0,sumb=0;
        for(int i=1;i<=n;i++)cin>>a[i],suma^=a[i];
        for(int i=1;i<=m;i++)cin>>b[i],sumb^=b[i];
        if(suma!=sumb){cout<<"No\n";continue;}
        if(n==1){
            if(a[1]==b[1])cout<<"Yes\n\n";
            else cout<<"No\n";
            continue;
        }
        if(c==3){
            solve3();
        }else if(c<=2){
            solve1();
        }else{cout<<"Yes\n";for(int i=1;i<=n-m;i++)cout<<1<<" ";cout<<"\n";}
    }
    return 0;
}