#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=505;
ll c,T,n,d[N][N],f[N][N],ans[N][N],g1[N][N],g2[N][N],g[N],inv[N],p=998244353;
vector<int> a[N];
ll qsm(ll x,ll y){
    ll sum=1;
    while(y){
        if(y%2) sum=sum*x%p;
        x=x*x%p;
        y/=2;
    }
    return sum;
}
void dfs(int x,int fa){
    vector<int> b;
    b.push_back(0);
    if(a[x].size()==1&&fa){
        d[x][1]=1;
        return;
    }
    for(int i=0;i<a[x].size();i++){
        int y=a[x][i];
        if(y==fa) continue;
        dfs(y,x);
        b.push_back(y);
    }
    memset(g1,0,sizeof(g1));
    memset(g2,0,sizeof(g2));
    g1[0][0]=1;
    for(int i=1;i<b.size();i++){
        for(int j=0;j<=n;j++){
            if(g1[i-1][j]==0) continue;
            for(int k=0;k<=n;k++){
                if(d[b[i]][k]==0) continue;
                g1[i][j+k]=(g1[i][j+k]+g1[i-1][j]*d[b[i]][k])%p;
            }
        }
    }
    g2[b.size()][0]=1;
    for(int i=b.size()-1;i>0;i--){
        for(int j=0;j<=n;j++){
            if(g2[i+1][j]==0) continue;
            for(int k=0;k<=n;k++){
                if(d[b[i]][k]==0) continue;
                g2[i][j+k]=(g2[i][j+k]+g2[i+1][j]*d[b[i]][k])%p;
            }
        }
    }
    for(int i=1;i<b.size();i++){
        memset(g,0,sizeof(g));
        for(int j=0;j<=n;j++){
            if(g1[i-1][j]==0) continue;
            for(int k=0;k<=n;k++){
                if(g2[i+1][k]==0) continue;
                g[j+k]=(g[j+k]+g1[i-1][j]*g2[i+1][k])%p;
            }
        }
        for(int j=0;j<=n;j++){
            if(d[b[i]][j]==0) continue;
            for(int k=0;k<=n;k++){
                if(g[k]==0) continue;
                d[x][j+1]=(d[x][j+1]+j*inv[j+k]%p*g[k]%p*d[b[i]][j]%p)%p;
                f[x][i]=(f[x][i]+j*inv[j+k]%p*g[k]%p*d[b[i]][j])%p;
            }
        }
    }
}
void dg(int x,int fa){
    vector<int> b;
    b.push_back(0);
    for(int i=0;i<a[x].size();i++){
        int y=a[x][i];
        if(y==fa) continue;
        b.push_back(y);
    }
    for(int i=0;i<=n;i++){
        if(ans[x][i]==0) continue;
        for(int j=1;j<b.size();j++){
            ans[b[j]][i]=(ans[b[j]][i]+ans[x][i]*f[x][j])%p;
            ans[b[j]][i+1]=(ans[b[j]][i+1]+ans[x][i]*(1-f[x][j]+p))%p;
        }
    }
    for(int i=1;i<b.size();i++) dg(b[i],x);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios_base::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>c>>T;
    for(int i=1;i<=500;i++) inv[i]=qsm(i,p-2);
    while(T--){
        cin>>n;
        memset(d,0,sizeof(d));
        memset(ans,0,sizeof(ans));
        memset(f,0,sizeof(f));
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            a[x].push_back(y);
            a[y].push_back(x);
        }
        dfs(1,0);
        ans[1][0]=1;
        dg(1,0);
        ll h=0;
        for(int i=1;i<=n;i++){
            for(ll j=0;j<=n;j++){
                h=(h+ans[i][j]*j)%p;
            }
        }
        cout<<h<<"\n";
        for(int i=1;i<=n;i++) a[i].clear();
    }
    return 0;
}
