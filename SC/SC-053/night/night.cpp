#include<bits/stdc++.h>
using namespace std;
const int N=755;
int c,T;
namespace sub3{
    int a[N],b;
    int n,m;
    void solve(){
        int res=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i],res^=a[i];
        cin>>b;
        if(res!=b)return cout<<"No\n",void();
        cout<<"Yes\n";
        for(int i=1;i<n;i++)cout<<1<<' ';cout<<'\n';
    }
}
namespace bf{
    int a[N],b[N],na[N],op[N];
    int n,m,fd;
    void dfs(int l,int r){
        if(fd)return;
        int len=r-l+1;
        if(len==m){
            for(int i=1;i<=m;i++)if(na[i+l-1]!=b[i])return;
            fd=1;
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<op[i]<<' ';
            cout<<'\n';
            return;
        }
        int a=na[l],b=na[l+1],c=na[r-1],d=na[r],x=na[l-1],y=na[r+1];
        op[n-len+1]=1;
        na[r+1]=a^b;
        dfs(l+2,r+1);
        na[r+1]=r;
        op[n-len+1]=2;
        na[l-1]=c^d;
        dfs(l-1,r-2);
        na[r-1]=x;
    }
    void solve(){
        cin>>n>>m;
        int ra=0,rb=0;
        fd=0;
        for(int i=1;i<=n;i++)cin>>a[i],ra^=a[i];
        for(int i=1;i<=m;i++)cin>>b[i],rb^=b[i];
        // cerr<<T<<' '<<n<<' '<<m<<'\n';
        if(ra!=rb)return cout<<"No\n",void();
        for(int i=1;i<=n;i++)na[i+n-1]=a[i];
        dfs(n,2*n-1);
        if(!fd)return cout<<"No\n",void();
    }
}
signed main(){
     freopen("night.in","r",stdin);
     freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>c>>T;
    if(c==3){
        while(T--)sub3::solve();
        return 0;
    }
    while(T--)bf::solve();
    return 0;
}