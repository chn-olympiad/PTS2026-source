#include<bits/stdc++.h>
#define int long long
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define lowbit(x) ((x)&-(x))
#define mid ((l+r)>>1)
#define pii pair<int,int> 

using namespace std;
const int N=2e5+5,mod=998244353;

int c,T,n,m;
int a[N],b[N],d[N];
int pre[N],suf[N];
int op[N],top;
bool check() {
    int k=n-m,l=n+1,r=n*2;
    for(int i=1;i<=n;i++) d[i+n]=a[i];
    for(int i=1;i<=k;i++) {
        if(op[i]==1) {
            d[++r]=(d[l]^d[l+1]);
            l+=2;
        }
        else {
            d[--l]=(d[r]^d[r-1]);
            r-=2;
        }
    } 
    bool ok=1;
    for(int i=1;i<=m;i++) {
        if(b[i]!=d[l+i-1]) ok=0;
    }
    return ok;
}
void solve() {
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(n==m) {
        bool ok=1;
        for(int i=1;i<=n;i++) {

            if(a[i]!=b[i]) ok=0;
        }
        if(ok) cout<<"Yes\n\n";
        else cout<<"No\n";
        return ;
    }

    int k=n-m;
    if(c<=2) {
        for(int S=0;S<(1<<k);S++) {
            for(int i=0;i<k;i++) {
                if((S>>i)&1) op[i+1]=2;
                else op[i+1]=1;
            }
            if(check()) {
                cout<<"Yes\n";
                for(int i=1;i<=k;i++) cout<<op[i]<<' ';
                cout<<'\n';
                return ;
            }
        }
        cout<<"No\n";
        return ;
    }
    else if(m==1) {
        int sum=0;
        for(int i=1;i<=n;i++) sum^=a[i];
        if(sum!=b[1]) {
            cout<<"No\n";
        }
        else {
            cout<<"Yes\n";
            for(int i=1;i<n;i++) cout<<1<<' ';
            cout<<'\n';
        }
        return ;
    }
    else if(m==2) {
        int sum=0;
        for(int i=1;i<=n;i++) sum^=a[i];
        if((b[1]^b[2])!=sum) {
            cout<<"No\n";
            return ;
        }
    }
    else if(c>=7&&c<=11) {
        top=0;
        int l=0,r=n-m;
        while(l>0||r>0) {
            // cerr<<"l=,r="<<l<<' '<<r<<"\n";
            if(l+r==1) {
                if(r) op[++top]=2,r--;
                else op[++top]=1,l--;
            }
            else if(r>1) op[++top]=2,l++,r-=2;
            else if(l>1) op[++top]=1,l-=2,r++;
            else {
                op[++top]=2;
                op[++top]=1;
                l--,r--;
            }
        }
        if(check()) {
            cout<<"Yes\n";
            for(int i=1;i<=k;i++) cout<<op[i]<<' ';
            cout<<'\n';
        }
        else {
            cout<<"No\n";
        }
        return ;
    }
    else {
        int sum=0;
        for(int i=1;i<=n;i++) sum^=a[i];
        for(int i=1;i<=m;i++) sum^=b[i];
        if(sum==0) {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<1<<' ';
            cout<<'\n';
        }
        else cout<<"No\n";
        return ;
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio();
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    while(T--) {
        solve();
    }
    return 0;
}
/*
g++ night.cpp -o 1 -std=c++14 -O2
*/
//Win@2026SX_Day1#AK!