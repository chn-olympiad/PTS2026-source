#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=5000;
int c,t,a[maxn],b[maxn],opt[maxn],n,m,flag;
bool check(){
    int q[maxn]={},h=n,t=2*n-1;
    for(int i=h;i<=t;i++)q[i]=a[i-h+1];
    for(int i=1;i<=n-m;i++){
        if(opt[i]==1)h+=2,q[t++]=(q[h-1] xor q[h-2]);
        else t-=2,q[h--]=(q[t+1] xor q[t+2]);
    }
    for(int i=h;i<=t;i++)if(q[i]!=b[i-h+1])return 0;
    return 1;
}
void dfs(int x){
    if(flag)return;
    if(x>n-m){
        if(check()){flag=1;return;}
        return;
    }
    opt[x]=1;dfs(x+1);
    if(flag)return;
    opt[x]=2;dfs(x+1);
}
void solve(){
    cin>>n>>m;int sum=0;flag=0;
    for(int i=1;i<=n;i++)cin>>a[i],sum=sum xor a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(c==3){
        if(sum==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1 ";
            cout<<"\n";
        }
        else cout<<"No\n\n";
    }
    else{
        dfs(1);
        if(flag){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<opt[i]<<" ";
            cout<<"\n";
        }else cout<<"No\n\n";
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)solve();
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
