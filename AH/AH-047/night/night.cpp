#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, m, a[10000], b[10000], t[10000], d[10000], ans[10000], l, r, f;
void dfs(int x, int c) {
    if(f) return;
    if(x==c) {
        for(int i=1;i<=n;i++) t[n+i]=a[i];
        l=n+1, r=2*n;
        for(int i=0;i<c;i++) {
            if(d[i]==1) t[r+1]=t[l]^t[l+1], r++, l+=2;
            else t[l-1]=t[r]^t[r-1], l--, r-=2;
        }
        int tf=1;
        for(int i=l;i<=r;i++) if(t[i]!=b[i-l+1]) {tf=0;break;}
        if(tf) {
            for(int i=0;i<c;i++) ans[i]=d[i];
            f=1;
        }
        return;
    }
    d[x]=1,dfs(x+1, c), d[x]=2, dfs(x+1, c);
    return;
}
void solve() {
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(n==m) {
        int f=0;
        for(int i=1;i<=n;i++) if(a[i]!=b[i]) f=1;
        if(!f) cout<<"Yes\n\n";
        else cout<<"No\n";
        return;
    }
    f=0, dfs(0,n-m);
    if(f) {cout<<"Yes\n";for(int i=0;i<n-m;i++) cout<<ans[i]<<' ';cout<<endl;}
    else cout<<"No\n";
    return;
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t;
    cin>>c>>t;
    if(c<=2) {
        while(t--) solve();
        return 0;
    }
    else if(c==3) {
        while(t--) {
            int t=0;
            cin>>n>>m;
            for(int i=1;i<=n;i++) cin>>a[i], t^=a[i];
            cin>>b[1];
            if(t==b[1]) {
                cout<<"Yes\n";
                for(int i=1;i<n;i++) cout<<1<<' ';
                cout<<endl;
            }
            else cout<<"No\n";
        }
    }
    return 0;
}
