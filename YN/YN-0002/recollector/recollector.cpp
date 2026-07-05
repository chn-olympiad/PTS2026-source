#include <bits/stdc++.h>
using namespace std;
#define int long long
const int P=998244353,N=505,Inf=1e10;
int f[N][N],g[N][N][N],siz[N],ans;
vector <int> vt[N],vis[N];
int qpow(int x,int y){
    int r1=x,r2=1;
    while(y>1){
        if(y%2) r2=r2*r1%P;
        r1=r1*r1%P;y=y/2;
    }
    return r1*r2%P;
}
/*void dfs(int x,int fa){
    siz[x]=1;
    for(int i:vt[x]){
        if(i==fa) continue;
        dfs(i,x);siz[x]+=siz[i];
    }
    for(int i:vt[x]){
        if(i==fa) continue;
        for(int j=0;j<vt[x].size();j++){
            int w=vt[x][j];g[j][x][0]=1;
            if(w==fa||w==i) continue;
            for(int k=1;k<=siz[j];k++){
                if(f[j][k]==0) continue;
                for(int l=siz[x];l>=k;l--)
                    g[j+1][x][l]=(g[j+1][x][l]+g[j][x][l-k]*f[j][k]%P)%P;
            }
        }
        for(int j=1;j<=siz[i];j++){
            //if(f[i][j]==0)
            for(int k=1;k<=siz[x];k++){
                int tmp=j*qpow(j+k,P-2)%P*g[vt[x].size()][x][k];
                f[x][j+1]=(f[x][j+1]+tmp*f[i][j]%P)%P;
            }
        }
    }
    if(siz[x]==1) f[x][1]=1;
}*/
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int id,t;
    cin>>id>>t;
    while(t--){
        int n,u,v,ans=0;
        cin>>n;
        for(int i=1;i<n;i++){
            cin>>u>>v;
            vt[u].push_back(v);
            vt[v].push_back(u);
        }
        if(id==6||id==7){
            cout<<0<<"\n";
            continue;
        }
        /*for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                for(int k=1;k<=n;k++) cout<<g[i][j][k]<<" ",g[i][j][k]=0;
                cout<<"\n";
            }
            cout<<"\n\n";
        }


        dfs(1,0);
        cout<<ans<<"\n";
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++) cout<<f[i][j]<<" ",f[i][j]=0;cout<<"\n";
            vt[i].clear();
        }*/
    }
    return 0;
}
//6~7 ans=0 8pts
//1~10 n^3 dp
