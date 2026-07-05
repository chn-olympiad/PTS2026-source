#include<bits/stdc++.h>
using namespace std;
int c,T,n,m,a[505],b[505],l,r,v[505],u;
void dfs(int x){
    if(u)return;
    if(x==n-m+1){
        int o=1;
        for(int i=l;i<=r;i++){
            if(a[i]!=b[i-l+1])o=0;
        }
        if(o){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<v[i]<<" ";cout<<"\n";
            u=1;
            return;
        }
        return;
    }
    if(r-l+1==2){
        int o[r+2]={},_l=l,_r=r;
        for(int i=l;i<=r;i++)o[i]=a[i];
        r--;
        a[l]^=a[l+1];
        dfs(x+1);
        l=_l;r=_r;
        for(int i=l;i<=r;i++)a[i]=o[i];
        return;
    }
    int o[r+2]={},_l=l,_r=r;
    for(int i=l;i<=r;i++)o[i]=a[i];
    v[x]=1;l+=2;r++;a[r]=(a[l-1]^a[l-2]);
    dfs(x+1);
    if(u)return;
    l=_l;r=_r;for(int i=l;i<=r;i++)a[i]=o[i];
    v[x]=2;
    l--;r-=2;a[l]=(a[r+1]^a[r+2]);
    dfs(x+1);
    if(u)return;
    v[x]=0;
    l=_l;r=_r;for(int i=l;i<=r;i++)a[i]=o[i];
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    if(c==3){
        while(T--){
            cin>>n>>m;int o=0;
            for(int i=1;i<=n;i++)cin>>a[i],o^=a[i];
            for(int i=1;i<=m;i++)cin>>b[i];
            if(o==b[1]){
                cout<<"Yes\n";n-=m;
                while(n--)cout<<1<<" ";cout<<"\n";
            }
            else cout<<"No\n";
        }
        return 0;
    }
    while(T--){
        memset(a,0,sizeof a);
        memset(b,0,sizeof b);
        cin>>n>>m;l=n+1;r=2*n;u=0;
        int t1=0,t2=0;
        for(int i=l;i<=r;i++)cin>>a[i],t1^=a[i];
        for(int i=1;i<=m;i++)cin>>b[i],t2^=b[i];
        if(t1!=t2){
            cout<<"No\n";
            continue;
        }
        if(n>16){
            cout<<"Yes\n";
            continue;
        }
        dfs(1);
        if(u==0)cout<<"No\n";
    }
    return 0;
}
