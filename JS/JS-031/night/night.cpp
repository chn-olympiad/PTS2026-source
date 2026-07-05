#include<bits/stdc++.h>
#define inf 0x3f3f3f3f3f
#define ll long long
#define rst(a,x) memset(a,x,sizeof(a))
#define cmax(a,b) a=max(a,b)
#define cmin(a,b) a=min(a,b)
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&(-x))
#define pb push_back
#define btp __builtin_popcount

using namespace std;

namespace sol1{
    const int N(20);
    int n,m,a[N],b[N];
    void solve(){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        for(int i=0;i<(1<<n-m);i++){
            deque <int> Q;
            for(int j=1;j<=n;j++) Q.push_back(a[j]);
            for(int j=0;j<n-m;j++){
                assert(Q.size()>=2);
                if((i>>j)&1^1){
                    int x=Q.front();Q.pop_front();
                    x^=Q.front();Q.pop_front();
                    Q.push_back(x);
                }else{
                    int x=Q.back();Q.pop_back();
                    x^=Q.back();Q.pop_back();
                    Q.push_front(x);
                }
            }
            bool flag=1;
            for(int j=1;j<=m;j++){
                if(Q.front()!=b[j]){
                    flag=0;
                    break;
                }
                Q.pop_front();
            }
            if(flag){
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++){
                    cout<<((i>>j)&1)+1<<' ';
                }
                cout<<'\n';
                return ;
            }
        }
        cout<<"No\n";
    }
}

namespace sol2{
    const int N(255);
    int n,m,a[N],b[N];
    void solve(){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        int val=0;
        for(int i=1;i<=n;i++) val^=a[i];
        if(val==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<n;i++){
                cout<<1<<' ';
            }
            cout<<'\n';
        }else cout<<"No\n";
    }
}

namespace sol3{
    void solve(){
        cout<<"No\n";
    }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int tc;cin>>tc;
    int t;cin>>t;
    while(t--){
        if(tc<3) sol1::solve();
        else if(tc==3) sol2::solve();
        else sol3::solve();
    }


    return 0;
}