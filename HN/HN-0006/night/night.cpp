#include<bits/stdc++.h>
using namespace std;
const int M=1055;
int n,m,T,_,fl;
int a[M],b[M];
vector<int>ans;
bool check(int l,int r){
    for(int i=l,j=1;i<=r;i++,j++){
        if(a[i]!=b[j])return 0;
    }
    return 1;
}
void dfs(int id,int lim,int l,int r){
    if(id>lim){
        if(check(l,r)){fl=1;}
        return;
    }
    int x,y;
    x=a[r--],y=a[r--];
    a[--l]=(x^y);
    dfs(id+1,lim,l,r);
    a[++r]=y,a[++r]=x;
    l++;
    if(fl){
        ans.emplace_back(2);
        return;
    }
    x=a[l++],y=a[l++];
    a[++r]=(x^y);
    dfs(id+1,lim,l,r);
    a[--l]=y,a[--l]=x;
    r--;
    if(fl){
        ans.emplace_back(1);
        return;
    }
}
void sol1(){
    cin>>n>>m;fl=0;ans.clear();
    for(int i=n+1;i<=n*2;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    dfs(1,n-m,n+1,n*2);
    if(fl){
        reverse(ans.begin(),ans.end());
        cout<<"Yes\n";
        for(int x:ans)cout<<x<<" ";
        cout<<"\n";
    }
    else cout<<"No\n";
}
void sol2(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    int sum=0;
    for(int i=1;i<=n;i++)sum^=a[i];
    if(sum==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<n;i++)cout<<"1 ";
        cout<<"\n";
    }
    else {
        cout<<"No\n";
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>_>>T;
    while(T--){
        if(_==3)sol2();
        else if(_<=2)sol1();
        else cout<<"No\n";
    }
    return 0;
}