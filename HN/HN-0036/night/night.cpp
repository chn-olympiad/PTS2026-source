#include<bits/stdc++.h>
using namespace std;
const int N=300;
int C,t,n,m,tmp,cnt,pos,a[N],b[N],c[N],Q[N],P[N],ans[N];
bool ck(){
    int sum;
    cnt=n;
    for(int i=1;i<=n;i++)c[i]=a[i];
    for(int i=1;i<=n-m;i++){
        if(Q[i]==1){
            sum=c[1]^c[2],cnt--;
            for(int i=1;i<cnt;i++)c[i]=c[i+2];
            c[cnt]=sum;
        }
        else{
            sum=c[cnt]^c[cnt-1],cnt--;
            for(int i=cnt;i>=2;i--)c[i]=c[i-1];
            c[1]=sum;
        }
    }
    // for(int i=1;i<=m;i++)cout<<b[i]<<" ";
    // for(int i=1;i<=m;i++)cout<<a[i]<<" ";
    for(int i=1;i<=m;i++)if(b[i]!=c[i])return 0;
    return 1;
}
void dfs(int wz){
    if(tmp)return;
    if(wz>n-m){
        if(ck()){
            tmp=1;
            for(int i=1;i<=n-m;i++)ans[i]=Q[i];
        }
        return;
    }
    Q[wz]=1;
    dfs(wz+1);
    Q[wz]=2;
    dfs(wz+1);
    return;
}
int g(int wz,int val){
    wz=(wz-val+n)%n;
    if(wz==0)wz=n;
    return wz;
}
void solve(int val){
    pos=1;
    int sum=0;
    for(int i=1;i<=n;i++){
        sum^=c[i],P[g(i,val)]=pos;
        if(sum==b[pos]&&pos<m)pos++,sum=0;
    }
    if(pos==m&&sum==b[m])pos++;
    cnt=n;
    for(int i=1;i<=n-m;i++){
        if(P[1]==P[2]){
            sum=P[1],cnt--;
            for(int i=1;i<cnt;i++)P[i]=P[i+2];
            P[cnt]=sum;
            Q[i]=1;
        }
        else{
            sum=P[cnt],cnt--;
            for(int i=cnt;i>=2;i--)P[i]=P[i-1];
            P[1]=sum;
            Q[i]=2;
        }
    }
    if(ck()){
        tmp=1;
        for(int i=1;i<=n-m;i++)ans[i]=Q[i];
    }
    return;
}
void work(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i],a[n+i]=a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    if(n<=16){
        tmp=0;
        dfs(1);
        if(tmp==1){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
            cout<<"\n";
            return;
        }
        cout<<"No\n";
        return;
    }
    if(m==1){
        tmp=0;
        for(int i=1;i<=n;i++)tmp^=a[i];
        if(tmp==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1 ";
            cout<<"\n";
            return;
        }
        cout<<"No\n";
        return;
    }
    tmp=0;
    for(int i=0;i<n;i++){
        for(int j=1;j<=n;j++)c[j]=a[j+i];
        solve(i);
        if(tmp)break;
    }
    if(tmp==1){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
        cout<<"\n";
        return;
    }
    cout<<"No\n";
    return;
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>t;
    while(t--)work();
    return 0;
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
