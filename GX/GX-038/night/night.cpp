#include<iostream>
#include<vector>
#define MXN 2510
#define ll long long
using namespace std;
ll n,m,a[MXN],cb[MXN],wb[MXN],op[MXN],lf=500,rf=499,c,T;
bool e=0;
bool check(){
    for(int i=1;i<=m;i++){
        if(a[lf+i-1]!=wb[i])return 0;
    }
    return 1;
}
void dfs(ll p,ll mx){
    if(p>mx){
        if(check()){
            e=1;return;
        }
        return;
    }
    op[p]=1;
    ll t1=a[lf],t2=a[lf+1];
    lf+=2;
    a[++rf]=t1^t2;
    dfs(p+1,mx);
    if(e)return;
    lf-=2;rf--;
    a[lf]=t1;a[lf+1]=t2;
    op[p]=2;
    t1=a[rf-1],t2=a[rf];
    rf-=2;
    a[--lf]=t1^t2;
    dfs(p+1,mx);
    if(e)return;
    rf+=2;lf++;
    a[rf-1]=t1;a[rf]=t2;
    return;
}
void solve1(){
    cin>>n>>m;
    lf=50;rf=49;
    e=0;
    for(int i=1;i<=n;i++)cin>>a[++rf];
    for(int i=1;i<=m;i++)cin>>cb[i];
    for(int i=1;i<=m;i++)wb[i]=cb[i];
    dfs(1,n-m);
    //for(int i=1;i<=m;i++)cout<<wb[i]<<endl;
    if(e){
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++)cout<<op[i]<<' ';
        cout<<endl;
        //for(int i=1;i<=m;i++)cout<<a[lf+i-1]<<" "<<wb[i]<<endl;
        //cout<<endl;
    }
    else cout<<"No"<<endl;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--)solve1();
    return 0;
}
