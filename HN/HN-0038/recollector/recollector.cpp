#include<bits/stdc++.h>
#define int unsigned long long
using namespace std;
const int mod=998244353,N=5e3+10;
int add(int a,int b){
    return (a+b)%mod;
}
int mul(int a,int b){
    return (a*b)%mod;
}
int ksm(int a,int b){
    int c=1;
    while(b){
        if(b&1) c=mul(c,a);
        a=mul(a,a);
        b>>=1;
    }
    return c;
}
int c,n,p[N][N],dp[N][N],pro[2][N],ans,inv[N],siz[N],T;
bool fl[N][N];
vector<int>v[N],dep[N];
void dfs(int x,int fa){
    siz[x]=1;
    for(int i:v[x]){
        if(i==fa) continue;
        dfs(i,x);
        for(int j:dep[i]){
            if(fl[x][j]==0){
                fl[x][j]=1;
                dep[x].push_back(j+1);
            }
        }
        siz[x]+=siz[i];
    }
    if(siz[x]==1){
        p[x][1]=1;
        dep[x].push_back(1);
        return;
    }
    for(int i:v[x]){
        if(i==fa) continue;
        int z=0;
        pro[z][0]=1;
        for(int j:v[x]){
            if(j==fa||j==i) continue;
            for(int k:dep[j]){
                for(int l=0;l<=siz[x]-k;l++){
                    pro[z^1][l+k]=add(pro[z^1][l+k],mul(pro[z][l],p[j][k]));
                }
            }
            for(int l=0;l<=n;l++)
                pro[z][l]=0;
            z^=1;
        }
        for(int j:dep[i]){
            for(int l=0;l<=siz[x]-j;l++){
                p[x][j+1]=add(p[x][j+1],mul(p[i][j],mul(pro[z][l],mul(j,inv[j+l]))));
                dp[x][i]=add(dp[x][i],mul(p[i][j],mul(pro[z][l],mul(l,inv[j+l]))));
            }
        }
        for(int l=0;l<=n;l++)
            pro[z][l]=0;
    }
    return;
}
void clear(){
    for(int i=1;i<=n;i++)
        v[i].clear(),siz[i]=0,dep[i].clear(),siz[i]=pro[0][i]=pro[1][i]=0;
    for(int i=0;i<=n;i++)
        for(int j=0;j<=n;j++)
            dp[i][j]=fl[i][j]=p[i][j]=0;
    ans=0;
    return;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--){
        clear();
        cin>>n;
        for(int i=1;i<=n;i++)
            inv[i]=ksm(i,mod-2);
        for(int i=1;i<n;i++){
            int l,r;
            cin>>l>>r;
            v[l].push_back(r);
            v[r].push_back(l);
        }
        dfs(1,1);
        for(int i=1;i<=n;i++){
            for(int j:v[i]){
                if(siz[j]>siz[i]) continue;
                ans=add(ans,mul(dp[i][j],siz[j]));
            }
        }
        cout<<ans<<'\n';
    }
    return 0;
}/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/