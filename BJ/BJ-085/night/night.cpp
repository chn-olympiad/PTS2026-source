#include <bits/stdc++.h>
#define rep(i,a,b) for(int i(a);i<b;++i)
#define per(i,a,b) for(int i(a);i>b;--i)
#define rept(i,a,b) for(int i(a);i<=b;++i)
#define pert(i,a,b) for(int i(a);i>=b;--i)
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define lowbit(x) ((x)&-(x))
#define fi first
#define se second
#define eb emplace_back
#define pb push_back
#define me(a,b) memset(a,b,sizeof(a))
#define umap unordered_map
#define uset unordered_set
#define mmap multimap
#define mset multiset
#define ll long long
#define ull unsigned long long
#define db double
#define ldb long double
#define pii pair<int,int>
using namespace std;
constexpr int N=1005;
int a[N],b[N],c[N];
int n,m,sa,sb;
bool dp[N][N];
void solve1(){
    sa=sb=0;
    rep(i,0,n) cin>>a[i],sa^=a[i];
    rep(i,0,m) cin>>b[i],sb^=b[i];
    if(sa^sb){
        cout<<"No\n";
        return;
    }
    rep(i,0,1<<n-m){
        int l=n,r=n*2-1;
        rept(j,l,r) c[j]=a[j-l];
        rep(j,0,n-m){
            if(i>>j&1) c[--l]=c[r--]^c[r--];
            else c[++r]=c[l++]^c[l++];
        }
        rept(j,l,r){
            if(b[j-l]^c[j]) goto end;
        }
        cout<<"Yes\n";
        rep(j,0,n-m){
            if(i>>j&1) cout<<"2 ";
            else cout<<"1 ";
        }
        cout<<'\n';
        return;
        end:;
    }
    cout<<"No\n";
}
void solve2(){
    sa=sb=0;
    rep(i,0,n) cin>>a[i],sa^=a[i];
    rep(i,0,m) cin>>b[i],sb^=b[i];
    if(sa^sb){
        cout<<"No\n";
    }else{
        cout<<"Yes\n";
        rep(i,0,n-m) cout<<"1 ";
        cout<<'\n';
    }
}
void solve3(){
    sa=sb=0;
    rep(i,0,n) cin>>a[i],sa^=a[i];
    rep(i,0,m) cin>>b[i],sb^=b[i];
    if(sa^sb){
        cout<<"No\n";
        return;
    }
    rep(i,0,n){
        int sum=0;
        rep(j,0,n){
            sum^=a[(i+j)%n];
            if(sum==b[0]){
                int r=(i+j)%n;
                if(i<r){
                }else{
                }
            }
        }
    }
}
void solve4(){
    sa=sb=0;
    rep(i,0,n) cin>>a[i],sa^=a[i];
    rep(i,0,m) cin>>b[i],sb^=b[i];
    if(sa^sb){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    rep(i,0,n-m) cout<<"1 ";
    cout<<'\n';
}
signed main(){
    // freopen("night/night2.in","r",stdin);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        if(c<=2) solve1();
        else if(c<=6){
            if(m==1) solve2();
            else solve3();
        }else solve4();
    }
    return 0;
}
