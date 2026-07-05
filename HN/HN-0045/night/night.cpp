#include<bits/stdc++.h>
using namespace std;
const int N=5e2+10;
int n,m,t,C,f,a[N],b[N],c[N];
int zl[N],ans[N];
void check(){
    int l=1,r=n;
    for(int i=1;i<=n;i++) c[i]=a[i];
    for(int i=1;i<=n-m;i++){
        if(zl[i]==1){
            r++;
            c[r]=c[l]^c[l+1];
            l+=2;
        }
        else{
            l--;
            c[l]=c[r]^c[r-1];
            r-=2;
        }
    }
    if(r-l+1!=m) return;
    for(int i=1;i<=m;i++)
        if(c[l+i-1]!=b[i]) return;
    f=1;
    for(int i=1;i<=n-m;i++) ans[i]=zl[i];
    return;
}
void dfs(int x){
    if(f) return;
    if(x==n-m+1){
        check();
        return;
    }
    for(int i=1;i<=2;i++) zl[x]=i,dfs(x+1);
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>t;
    while(t--){
        cin>>n>>m;f=0;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(C<=2){
            dfs(1);
            if(f){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<ans[i]<<' ';
                cout<<"\n";
            }
            else cout<<"No\n";
        }
        else if(m==1){
            int sum=0;
            for(int i=1;i<=n;i++) sum^=a[i];
            if(sum==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-1;i++) cout<<'1 ';
                cout<<"\n";
            }
            else cout<<"No\n";
        }
    }
    return 0;
}