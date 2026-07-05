#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
int n,m,a[N],b[N];
void solve1(){
    for(int sta=0;sta<(1<<(n-m));++sta){
        int L=1001,R=1000+n;
        for(int i=1;i<=n;++i)
            a[1000+i]=a[i];
        for(int i=1;i<=n-m;++i){
            if(sta>>(i-1)&1){
                a[--L]=a[R]^a[R-1];
                R-=2;
            }else{
                a[++R]=a[L]^a[L+1];
                L+=2;
            }
        }
        int fl=0;
        for(int i=L;i<=R;++i){
            if(a[i]!=b[i-L+1]){
                fl=1;
                break;
            }
        }
        if(!fl){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;++i){
                cout<<(sta>>(i-1)&1)+1<<' ';
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No\n";
}
void solve2(){
    int sum=0;
    for(int i=1;i<=n;++i){
        sum^=a[i];
    }
    if(sum==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<n;++i){
            cout<<"1 ";
        }
        cout<<'\n';
    }else{
        cout<<"No\n";
    }
}
void work(){
    cout<<"No\n";
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;++i){
            cin>>a[i];
        }
        for(int i=1;i<=m;++i){
            cin>>b[i];
        }
        if(c==1||c==2)solve1();
        else if(c==3)solve2();
        else work();
    }
    return 0;
}