#include <bits/stdc++.h>

#define int long long

using namespace std;

#define fileio(x,y) freopen(x,"r",stdin),freopen(y,"w",stdout)
#define tup tuple<int,int,int>
#define fir(x) (get<0>(x))
#define sec(x) (get<1>(x))
#define thr(x) (get<2>(x))
#define pii pair<int,int>
#define pb emplace_back
#define i12 __int128_t
#define mt make_tuple
#define mp make_pair
#define LL long long

const int   mod=998244353;
const int   maxn=250+10;

int a[maxn],b[maxn],op[maxn];
int tid,n,m;

void lv(int &x) { x=(x-2+n)%n+1; return; }
void rv(int &x) { x=x%n+1; return; }

bool dfs(int dep,int l,int r)
{
    if(dep>n-m)
    {
        for(int i=l,j=1; i!=r; i=i%n+1,j++) if(a[i]!=b[j]) return false;
        cout<<"Yes"<<'\n';
        for(int i=1; i<=n-m; i++) cout<<op[i]<<' '; cout<<'\n';
        return true;
    }
    int tx,ty;
    // op left to right
    tx=a[l]; rv(l); ty=a[l]; rv(l); rv(r); a[r]=tx^ty; op[dep]=1;
    if(dfs(dep+1,l,r)) return true;
    lv(r); lv(l); a[l]=ty; lv(l); a[l]=tx;
    // op right to left
    tx=a[r]; lv(r); ty=a[r]; lv(r); lv(l); a[l]=tx^ty; op[dep]=2;
    if(dfs(dep+1,l,r)) return true;
    rv(l); rv(r); a[r]=ty; rv(r); a[r]=tx;
    return false;
}

void work()
{
    /* Code */
    cin>>n>>m; int s1=0,s2=0;
    for(int i=1; i<=n; i++) cin>>a[i],s1^=a[i];
    for(int i=1; i<=m; i++) cin>>b[i],s2^=b[i];
    if(s1!=s2) return (void)(cout<<"No"<<'\n');
    if(m==1) cout<<"Yes"<<'\n';
    if(!dfs(1,1,n)) cout<<"No"<<'\n';
    return;
}

signed main()
{
    fileio("night.in","night.out");
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>tid>>t;
    while(t--) work();
    return 0;
} // Cellinia Texas.