#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define mod (998244353ll)
using namespace std;
int id,t;
int n,m,a[255],b[255],c[255],op[255],ans;
void dfs(int x){
    if(x==n-m+1){
        int l=n+1,r=n+n;
        for(int i=1;i<=n;i++)c[i+n]=a[i];
        for(int i=1;i<=n-m;i++){
            if(op[i]==2){
                c[l-1]=c[r]^c[r-1];
                l--,r-=2;
            }
            else{
                c[r+1]=c[l]^c[l+1];
                l+=2,r++;
            }
        }
        int flg=1;
        for(int i=l;i<=r;i++)if(c[i]!=b[i-l+1])flg=0;
        if(flg==1){
            ans=1;
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<op[i]<<" ";
        }
        return;
    }
    if(ans==1)return;
    op[x]=1;
    dfs(x+1);
    if(ans==1)return;
    op[x]=2;
    dfs(x+1);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>id>>t;
    while(t--){
        ans=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        dfs(1);
        if(ans==0)cout<<"No";
        cout<<"\n";
    }
    return 0;
}
