#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fr first
#define sc second
#define pii pair<int,int>
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define ro(i,r,l) for(int i=r;i>=l;i--)
const int N=5005,M=998244353;
int qpow(int x,int y){
    int rs=1;
    while (y){
        if (y&1)
            rs=rs*x%M;
        x=x*x%M,y>>=1;
    }
    return rs;
}
int Case,T,n,dp[N][N],spre[N][N],ssuf[N][N],siz[N],rs[N];
vector<int>e[N];
void dfs(int u,int fa){
    rs[u]=0;
    fo(i,0,n)
        dp[u][i]=0;
    siz[u]=1;
    int cson=0;
    for (auto v:e[u]){
        if (v==fa)
            continue;
        cson++;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    if (siz[u]==1){
        dp[u][1]=1;
        return;
    }
    fo(i,0,siz[u])
        fo(j,0,cson+1)
            spre[j][i]=0;
    spre[0][0]=1;
    int x=0;
    for (auto v:e[u]){
        if (v==fa)
            continue;
        x++;
        fo(i,1,siz[v])
            fo(j,i,siz[u])
                (spre[x][j]+=spre[x-1][j-i]*dp[v][i]%M)%=M;
    }
    fo(i,0,siz[u])
        fo(j,0,cson+1)
            ssuf[j][i]=0;
    ssuf[cson+1][0]=1;
    x=cson+1;
    reverse(e[u].begin(),e[u].end());
    for (auto v:e[u]){
        if (v==fa)
            continue;
        x--;
        fo(i,1,siz[v])
            fo(j,i,siz[u])
                (ssuf[x][j]+=ssuf[x+1][j-i]*dp[v][i]%M)%=M;
    }
    reverse(e[u].begin(),e[u].end());
    x=0;
    for (auto v:e[u]){
        if (v==fa)
            continue;
        x++;
        fo(i,2,siz[v]+1){
            int p=i-1,ss=0,sss=0;
            fo(s,1,siz[u]){
                int sum=0;
                fo(j,0,s-(i-1))
                    (sum+=spre[x-1][j]*ssuf[x+1][s-(i-1)-j]%M)%=M;
                sum=sum*dp[v][i-1]%M;
                (sss+=sum)%=M;
                (ss+=qpow(s,M-2)*sum%M)%=M;
            }
            ss=ss*qpow(sss,M-2)%M;
            p=p*ss%M;
            (rs[v]+=dp[v][i-1]%M*((M+1-p)%M)%M)%=M;
            (dp[u][i]+=dp[v][i-1]%M*p%M)%=M;
        }
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>Case>>T;
    while (T--){
        cin>>n;
        fo(i,1,n)
            e[i].clear();
        bool sb=1;
        fo(i,1,n-1){
            int u,v;
            cin>>u>>v;
            sb&=(u==i&&v==i+1);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        if (sb){
            cout<<"0\n";
            continue;
        }
        dfs(1,0);
        int ans=0;
        fo(i,1,n)
            (ans+=rs[i]*siz[i]%M)%=M;
        cout<<ans<<'\n';
    }
    return 0;
}