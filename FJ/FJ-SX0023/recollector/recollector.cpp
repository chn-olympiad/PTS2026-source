#include<bits/stdc++.h>
#define int long long
using namespace std;
bool Mbe;
const int N=5e3+10;
const int p=998244353;

int qpow(int a,int index){
    int ans=1;
    while(index){
        if(index&1) ans=ans*a%p;
        a=a*a%p; index>>=1;
    }
    return ans;
}
int inv[N];
void init(int n){
    for(int i=0;i<=n;i++) inv[i]=qpow(i,p-2);
}

struct node{
    int to,nxt;
}edge[N*2]; int cnt;
int head[N];
void add(int u,int v){
    edge[++cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
}
void adde(int u,int v){
    add(u,v); add(v,u);
}

int f[N][N],lsg[N][N],g[N][N],tg[N][N];
int siz[N],dep[N];
int ans=0;
void dfs1(int u,int fa){
    siz[u]=1; dep[u]=1; g[u][0]=1;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to; if(v==fa) continue;
        dfs1(v,u);
        for(int j=0;j<=siz[u];j++){
            lsg[u][j]=g[u][j]; g[u][j]=0;
        }

        for(int j=0;j<=siz[u];j++){
            if(lsg[u][j]==0) continue;
            for(int k=1;k<=dep[v];k++){
                g[u][j+k]=(g[u][j+k]+lsg[u][j]*f[v][k]%p)%p;
            }
        }
        dep[u]=max(dep[u],dep[v]+1);
        siz[u]+=siz[v];
    }

    if(siz[u]==1){
        f[u][1]=1;
    }

    //cout<<"g"<<u<<"\n";
    //for(int i=1;i<=siz[u];i++) cout<<g[u][i]<<" "; cout<<"\n";

    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to; if(v==fa) continue;

        int notz=1;//we need to find the first not-zero f to re-solve the origin g.
        for(int k=1;k<=dep[v];k++){
            if(f[v][k]!=0){
                notz=k; break;
            }
        }
        //cout<<notz<<"\n";

        int invf=qpow(f[v][notz],p-2);//OK, initially calculate the inv of the f, to quicker re-solve
        for(int j=notz;j<=siz[u]-siz[v]+notz;j++){
            int tmp=g[u][j]; if(tmp==0){
                tg[u][j-notz]=0;
                continue;
            }
            for(int k=1;k<=dep[v];k++){
                if(k!=notz) tmp=(tmp-f[v][k]*tg[u][j-k]%p+p)%p; //if it's not the place we choose, just minus it.
                if(tmp==0){
                    break;
                }
            }
            if(j>=notz) tg[u][j-notz]=tmp*invf%p;//re-solve. remember if there is no zero in the very begin of f, that means lots of g will not be included.
        }

        //cout<<"tg"<<u<<","<<v<<"\n";
        //for(int j=1;j<=dep[u];j++) cout<<tg[u][j]<<" "; cout<<"\n";

        int nowp=0;
        for(int j=0;j<=siz[u]-siz[v];j++){
            if(tg[u][j]==0) continue;
            for(int k=1;k<=dep[v];k++){
                int q=tg[u][j]*f[v][k]%p*inv[j+k]%p*k%p;
                nowp=(nowp+q)%p;
                f[u][k+1]=(f[u][k+1]+q)%p;
            }
        }

        ans=(ans+(siz[u]-1-siz[v])*nowp%p)%p;
    }

    //cout<<"f"<<u<<"\n";
    //for(int i=1;i<=dep[u];i++) cout<<f[u][i]<<" "; cout<<"\n";
}


void fake_main(){
    int n; cin>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        adde(u,v);
    }
    init(n);

    dfs1(1,0);

    cout<<ans<<"\n";

    for(int i=0;i<=n;i++){
        head[i]=0; siz[i]=0; dep[i]=0;
        for(int j=0;j<=n;j++){
            f[i][j]=g[i][j]=tg[i][j]=lsg[i][j]=0;
        }
    }
    cnt=0; ans=0;
}

bool Med;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cerr<<(&Med-&Mbe)/1048576.0<<"MB\n";
    int c,t; cin>>c>>t;
    while(t--) fake_main();
    cerr<<clock()*1.0/CLOCKS_PER_SEC*1000<<" ms";
}
