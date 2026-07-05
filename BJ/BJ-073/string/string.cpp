#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k,nn;
char a[210],way[210];
bool f,ff;
bool com(int l,int r){
    for(int i=l;i<=r;i++){
        if(way[i]<a[i-l+1])return true;
        if(way[i]>a[i-l+1])return false;
        if(i-l+1>=n)return false;
    }
    return true;
}
bool yes1(){
    for(int i=1;i<=nn-n+1;i++){
        for(int j=1;j<=n;j++){
            int k=i+j-1;
            if(a[j]!=way[k])break;
            if(j==n)return true;
        }
    }
    return false;
}
bool yes2(){
    int cnt=0;
    for(int i=1;i<=nn;i++){
        for(int j=i;j<=nn;j++){
            if(com(i,j))cnt++;
        }
    }
    if(cnt==k)return true;
    return false;
}
void dfs(int x){
    if(f)return;
    if(x>nn){
        if(yes1()&&yes2()){
            for(int i=1;i<=nn;i++)cout<<way[i];
            cout<<'\n';
            f=true;
        }
        return;
    }
    way[x]='0';
    dfs(x+1);
    if(f)return;
    way[x]='1';
    dfs(x+1);
    if(f)return;
}
void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++)cin>>a[i];
    f=false;
    nn=n;
    while(!f){
        int cnt=0;
        dfs(1);
        nn++;
        if(nn==16)break;
    }
    if(!f)cout<<"Impossible"<<'\n';
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--)solve();
    return 0;
}
