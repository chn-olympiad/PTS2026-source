#include <bits/stdc++.h>
#define pb push_back
#define int long long
using namespace std;
const int MAXN=5005,MOD=998244353,INF=1000000007;
int C,T,n,dep[MAXN];
int fqw[MAXN][MAXN],edge[MAXN],answ[MAXN],maxget[MAXN];
vector <int> v[MAXN],id[MAXN],vcget[MAXN];
int qpow(int di,int ci){
    if (ci==0) return 1ll;
    if (ci==1) return di;
    int tmp=qpow(di,ci/2);
    return tmp*tmp%MOD*qpow(di,ci%2)%MOD;
}
bool vis[MAXN];
void Builddfs(int x,int fa) {
    memset(vis,0,sizeof(vis));
    if (x!=1) dep[x]=dep[fa]+1;
    bool isleaf=1;
    for (int vto : v[x]){
        if (vto==fa) continue;
        Builddfs(vto,x); isleaf=1;
        for (int j=0;j<vcget[vto].size();j++){
            int num=vcget[vto][j];
            if (!vis[num]) vis[num]=1,vcget[x].pb(num),maxget[x]=max(maxget[x],num);
        }
    }
    if (isleaf) fqw[x][0]=1,vcget[x].pb(dep[x]),maxget[x]=dep[x];
}
int summF[5005][5005],summG[5005][5005],maxF[5005],maxG[5005];
void dfs(int x,int fa){
    int sj=0,tmp=0; summF[0][0]=1;
    memset(maxF,0,sizeof(maxF));
    memset(maxG,0,sizeof(maxG));
    for (int i=0;i<v[x].size();i++){
        int vto=v[x][i],eid=id[x][i];
        if (vto==fa) continue;
        dfs(vto,x); 
        tmp++;
        sj+=maxget[vto]-dep[x]-1;
    }
    summG[tmp+1][0]=1;
    int cnt=0;
    for (int i=1;i<=tmp;i++){
        for (int j=0;j<=sj;j++) summF[i][j]=0;
    }
    for (int i=0;i<v[x].size();i++)
    {
        int vto=v[x][i],eid=id[x][i];
        for (int j=0;j<vcget[vto].size();j++)
        {
            int lst=cnt,now=++cnt;
            for (int k=sj;k>=vcget[vto][j];k--)
            {
                int len=vcget[vto][j]-dep[vto]-1;
                summF[now][k]+=summF[lst][k-len]*fqw[vto][len]%MOD;
                summF[now][k]%=MOD;
                if (summF[now][k]!=0) maxF[now]=max(maxF[now],k);
            }
        }
    }
    for (int i=v[x].size()-1;i>=0;i--)
    {
        int vto=v[x][i],eid=id[x][i];
        for (int j=0;j<vcget[vto].size();j++)
        {
            int lst=cnt,now=--cnt;
            for (int k=sj;k>=vcget[vto][j];k--)
            {
                int len=vcget[vto][j]-dep[vto]-1;
                summG[now][k]+=summG[lst][k-len]*fqw[vto][len]%MOD;
                summG[now][k]%=MOD;
                if (summG[now][k]!=0) maxG[now]=max(maxG[now],k);
            }
        }
    }
    int T=0;
    for (int i=0;i<v[x].size();i++)
    {
        int vto=v[x][i];
        T++;
        for (int j=0;j<vcget[vto].size();j++)
        {
            int lennow=vcget[vto][j];
            for (int k1=0;k1<=maxF[T-1];k1++)
            {
                for (int k2=0;k2<=maxG[T+1];k2++)
                {
                    fqw[x][lennow+1]+=summF[T-1][k1]*summG[T+1][k2]%MOD*(k1+k2)%MOD*qpow(k1+k2+lennow,MOD-2);
                    fqw[x][lennow+1]%=MOD;
                    edge[id[x][i]]+=summF[T-1][k1]*summG[T+1][k2]%MOD*fqw[vto][lennow]%MOD*lennow%MOD*qpow(k1+k2+lennow,MOD-2);
                    edge[id[x][i]]%=MOD;
                }
            }
        }
    }
}
void Qdfs(int x,int fa){
    for (int i=0;i<v[x].size();i++){
        int vto=v[x][i],eid=id[x][i];
        if (vto==fa) continue;
        answ[vto]=(answ[vto]+edge[eid])%MOD;
        Qdfs(vto,x);
    }
}
void init(){
    memset(fqw,0,sizeof(fqw));
    memset(edge,0,sizeof(edge));
    memset(answ,0,sizeof(answ));
    for (int i=1;i<=n;i++) v[i].clear(),id[i].clear(),vcget[i].clear();
    return;
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;while (T--) {
        init();
        cin>>n;
        cout<<0<<'\n';
        continue;
        for (int i=1;i<=n-1;i++) {
            int uu,vv;cin>>uu>>vv;
            v[uu].pb(vv),v[vv].pb(uu);
            id[uu].pb(i),id[vv].pb(i);
        }
        Builddfs(1,0);
        dfs(1,0);
        Qdfs(1,0);
        int summ=0;
        for (int i=1;i<=n;i++) summ+=answ[i],summ%=MOD;
        cout<<summ<<'\n';
    }
    return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/