#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005;
const int mod=998244353;
int ans;
int siz[N];
int p[N][N];
int sump[20][N];
int dcdv[N];
vector <int> v[N],cmp;
inline int qp(int x,int d) {
    int ret=1;
    while(d) {
        if(d & 1) ret=ret*x%mod;
        x=x*x%mod; d >>= 1;
    }
    return ret;
}
inline void rundown(int x,int dep,int nowsum,int l,int r) {
    // cout << "rundown " << x << " " << dep << " " << nowsum << " " << l << " " << r << endl;
    if(l==r) {
        for(int i=1;i<=siz[v[x][l]];++i)
            for(int j=0;j<=nowsum;++j) {
                // cout << "findadd : " << x << " " << i+1 << " + " << j << " " << p[v[x][l]][i]*sump[dep][j]%mod*i%mod*dcdv[i+j]%mod << "\n";
                p[x][i+1]=(p[x][i+1]+p[v[x][l]][i]*sump[dep][j]%mod*i%mod*dcdv[i+j])%mod;
                ans=(ans+p[v[x][l]][i]*sump[dep][j]%mod*i%mod*siz[v[x][l]]%mod*dcdv[i+j])%mod;
            }
        for(int j=0;j<=nowsum;++j) sump[dep][j]=0;
        return ;
    }
    int mid=(l+r) >> 1;
    for(int i=0;i<=nowsum;++i)
        sump[dep+1][i]=sump[dep][i];
    int G=0;
    for(int te=l;te<=mid;++te) {
        for(int j=nowsum+G;j>=0;--j) {
            for(int i=1;i<=siz[v[x][te]];++i)
                sump[dep+1][i+j]=(sump[dep+1][i+j]+p[v[x][te]][i]*sump[dep+1][j])%mod;
            sump[dep+1][j]=0;
        }
        G+=siz[v[x][te]];
    }
    rundown(x,dep+1,nowsum+G,mid+1,r);
    for(int i=0;i<=nowsum;++i)
        sump[dep+1][i]=sump[dep][i];
    G=0;
    for(int te=mid+1;te<=r;++te) {
        for(int j=nowsum+G;j>=0;--j) {
            for(int i=1;i<=siz[v[x][te]];++i)
                sump[dep+1][i+j]=(sump[dep+1][i+j]+p[v[x][te]][i]*sump[dep+1][j])%mod;
            sump[dep+1][j]=0;
        }
        G+=siz[v[x][te]];
    }
    rundown(x,dep+1,nowsum+G,l,mid);
    for(int j=0;j<=nowsum;++j) sump[dep][j]=0;
}
inline void dfs(int x,int f) {
    siz[x]=1;
    if(f && v[x].size()==1) {
        p[x][1]=1;
        return ;
    }
    for(int i=0;i<v[x].size();++i)
        if(v[x][i]!=f) dfs(v[x][i],x),siz[x]+=siz[v[x][i]];
    for(int i=0;i<v[x].size();++i) 
        if(v[x][i]!=f) cmp.push_back(v[x][i]);
    swap(cmp,v[x]); cmp.clear();
    sump[0][0]=1; rundown(x,0,0,0,v[x].size()-1);
}
signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    for(int i=1;i<N;++i) dcdv[i]=qp(i,mod-2);
    // for(int i=1;i<=8;++i) cout << dcdv[i] << " "; cout << "\n";
    int c,T; cin >> c >> T;
    for(int te=1;te<=T;++te) {
        for(int i=0;i<N;++i) v[i].clear();
        memset(p,0,sizeof(p));
        ans=0;
        int n; cin >> n;
        for(int i=1;i<n;++i) {
            int x,y; cin >> x >> y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs(1,0);
        int sumsiz=0;
        for(int i=2;i<=n;++i)
            sumsiz=(sumsiz+siz[i])%mod;
        // cout << "check P\n";
        // for(int i=1;i<=n;++i,cout << "\n")
            // for(int j=1;j<=siz[i];++j)
                // cout << p[i][j] << " ";
        // cout << "check " << sumsiz << " " << ans << "\n";
        cout << (sumsiz-ans+mod)%mod << "\n";
    }
    return 0;
}