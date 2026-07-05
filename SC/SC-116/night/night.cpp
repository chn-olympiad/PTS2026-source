#include<bits/stdc++.h>
using namespace std;
const int N=1005;
int c,T,n,m,a[N],b[N];
namespace bf{
    int op[N];
    bool dfs(int i,int l,int r){
        // cerr<<i<<' '<<l<<' '<<r<<'\n';
        if(i==n-m+1){
            bool f=1;
            for(int i=1;i<=m;i++)f&=(a[i+l-1]==b[i]);
            return f;
        }
        int v=a[r+1];
        a[r+1]=a[l]^a[l+1],op[i]=1;
        if(dfs(i+1,l+2,r+1))return 1;
        op[i]=0,a[r+1]=v;
        v=a[l-1];
        a[l-1]=a[r]^a[r-1],op[i]=2;
        if(dfs(i+1,l-1,r-2))return 1;
        op[i]=0,a[l-1]=v;
        return 0;
    }
    int main(){
        // cerr<<n<<' '<<m<<"\n";
        for(int i=1;i<=n;i++)a[i+n]=a[i],a[i]=0;
        for(int i=2*n+1;i<=3*n;i++)a[i]=0;
        if(dfs(1,n+1,2*n)){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
                cout<<op[i]<<' ';
            cout<<"\n";
        }else cout<<"No\n";
        return 0;
    }
}
namespace m1{
    int main(){
        for(int i=1;i<=n;i++)b[1]^=a[i];
        if(b[1])cout<<"No\n";
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
                cout<<1<<" ";
            cout<<"\n";
        }
        return 0;
    }
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(cin>>c>>T;T--;){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(m==1)m1::main();
        else bf::main();
    }
    cout.flush();
    fclose(stdin);
    fclose(stdout);
    return 0;
}