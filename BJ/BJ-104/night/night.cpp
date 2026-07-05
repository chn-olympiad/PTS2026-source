#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,n,m,c;
int a[255],b[255];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        int cc=0;
        unordered_map<int,int>mp;
        for(int i=1;i<=n;i++)cin>>a[i],cc^=a[i];
        for(int i=1;i<=n;i++){
            int nw=0;
            for(int j=i;j<=n;j++)nw^=a[j],mp[nw]=mp[nw^cc]=1;
        }
        mp[0]=mp[cc]=1;
        bool flag=1;
        for(int i=1;i<=m;i++)cin>>b[i],cc^=b[i],flag&=mp[b[i]];
        if(cc==0&&flag){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"2 ";cout<<'\n';
        }
        else{
            cout<<"No\n";
        }

    }
    return 0;
}
