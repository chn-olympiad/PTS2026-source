#include<bits/stdc++.h>
using namespace std;
const int N=10005;
int eps=3000;
int a[N],b[N];
int n,m;
int ans[N];
int fl=0;
void dfs(int i,int s,int t){
    if(fl)return;
    if(i>n-m){
        for(int j=1;j<=m;++j){
            if(a[s+j-1]!=b[j])break;
            if(j==m){
                cout<<"Yes\n";
                for(int k=1;k<=n-m;++k)cout<<ans[k]<<" ";
                cout<<"\n";
                fl=1;
            }
        }
        return;
    }
    ans[i]=1;
    int l1=a[s],l2=a[s+1];
    a[t+1]=l1^l2;
    dfs(i+1,s+2,t+1);
    a[s]=l1,a[s+1]=l2;
    ans[i]=2;

    l1=a[t],l2=a[t-1];
    a[s-1]=l1^l2;
    dfs(i+1,s-1,t-2);
    a[t]=l1,a[t-1]=l2;
    ans[i]=0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    //cout<<t<<"\n";
   // return 0;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;++i) cin>>a[eps+i];
        for(int i=1;i<=m;++i) cin>>b[i];
        fl=0;
        dfs(1,eps+1,eps+n);
        //cout<<t<<"::";
        if(fl==0) cout<<"No\n";
    }
    return 0;
}
