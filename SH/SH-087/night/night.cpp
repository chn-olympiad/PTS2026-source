#include<bits/stdc++.h>
using namespace std;
#define int long long
const int Maxn=255;
int c,t,n,m,a[Maxn],b[Maxn],p[Maxn],ans;
void check(){
    int d[3*n+5],h=n+1,t=2*n;
    memset(d,0,sizeof(d));
    for(int i=h;i<=t;i++) d[i]=a[i-n];
    for(int i=1;i<=n-m;i++){
        if(p[i]==1){
            d[++t]=d[h]^d[h+1];
            h+=2;
        }
        else{
            d[--h]=d[t]^d[t-1];
            t-=2;
        }
    }
    bool flag=true;
    for(int i=1;i<=m;i++)
    if(d[i+h-1]!=b[i]){
        flag=false; break;
    }
    if(flag){
        ans=1;
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++) cout<<p[i]<<" ";
        cout<<endl;
    }
}
void dfs(int x){
    if(ans) return;
    if(x>n-m){
        check(); return;
    }
    p[x]=1;
    dfs(x+1);
    p[x]=2;
    dfs(x+1);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(c>=0&&c<=2){
            ans=0;
            dfs(1);
            if(!ans) cout<<"No"<<endl;
        }
        if(c==3){
            int sum=a[1];
            for(int i=2;i<=n;i++) sum^=a[i];
            if(sum==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++) cout<<1<<" ";
                cout<<endl;
            }
            else cout<<"No"<<endl;
        }
    }
    return 0;
}
