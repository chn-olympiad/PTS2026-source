#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t;
int n,m;
int a[100005];
int b[100005];
int cnt=0;
int op[100005];
bool f=0;
bool check(int a[],int b[]){
    for(int i=1;i<=m;i++){
        if(b[i]!=a[i])return false;
    }return true;
}
void dfs(int cur,int A[],int len){
    cnt++;
    if(cnt>5e6)return;
    // for(int i=1;i<=len;i++)cout<<A[i]<<" ";
    // cout<<'\n';
    if(f)return;
    if(len==m){
        // cout<<len<<"\n";
        if(check(A,b)){
            f=1;
            cout<<"Yes\n";
            for(int i=1;i<cur;i++)cout<<op[i]<<" ";
            cout<<"\n";
        }
        return;
    }int d[505];
    // for(int i=1;i<=len;i++)cout<<A[i]<<" ";
    // cout<<A[1]<<" "<<A[2]<<'\n';
     d[len-1]=(A[1]^A[2]);
    for(int i=3;i<=len;i++)d[i-2]=A[i];
    // cout<<A[1]<<" "<<A[2]<<'\n';
   
    op[cur]=1;
    dfs(cur+1,d,len-1);
    for(int i=1;i<=len-2;i++)d[i+1]=A[i];
    d[1]=(A[len-1]^A[len]);
    op[cur]=2;
    dfs(cur+1,d,len-1);
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cnt=0;
        f=0;
        if(c==4){
            cin>>n>>m;
            int sum=0;
            for(int i=1;i<=n;i++)cin>>a[i],sum^=a[i];
            for(int j=1;j<=m;j++)cin>>b[j];
            if(sum==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1 ";
                cout<<"\n";
            }else cout<<"No\n";
        }else{
            cin>>n>>m;
            for(int i=1;i<=n;i++)cin>>a[i];
            for(int j=1;j<=m;j++)cin>>b[j];
            dfs(1,a,n);
            if(f==0)cout<<"No\n";
        }
        
    }
    return 0;
}
/*
cute zrr
i am zrr
*/