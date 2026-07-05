#include<bits/stdc++.h>
using namespace std;
#define ft first
#define sd second
const int N=4e5+5;
int n,C,T;
int F[N][21],dep[N];
int f[51][51],g[N],sum[N],bb[N];
pair<int,int>a[N];
int fa[N],faa[N],ru[N];
int duii[N],duij[N],ri,rj;
int v[N<<1],h[N],nt[N<<1],cnt;
void add(int x,int y){
    v[++cnt]=y;
    nt[cnt]=h[x];
    h[x]=cnt;
}
void dfs(int x,int fa){
    g[x]=sum[x]=bb[x]=0;
    for(int i=h[x];i;i=nt[i])
        if(v[i]!=fa){
            dfs(v[i],x),g[x]+=sum[v[i]],sum[x]+=sum[v[i]];
        }
    sum[x]+=g[x];
    if(!g[x])bb[x]=g[x]=sum[x]=1;
}
int getlca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=20;i>=0;--i)
        if(dep[F[x][i]]>=dep[y])x=F[x][i];
    if(x==y)return x;
    for(int i=20;i>=0;--i)
        if(F[x][i]!=F[y][i])x=F[x][i],y=F[y][i];
    return F[x][0];
}
void dfss(int x){
    dep[x]=dep[F[x][0]=faa[x]]+1;
    for(int i=1;i<=20;++i)
    F[x][i]=F[F[x][i-1]][i-1];
    for(int i=h[x];i;i=nt[i])
        if(v[i]!=faa[x])faa[v[i]]=x,dfss(v[i]);
}
int getval(int x,int y){
    if(!x)return 0;
    if(f[x][y])return f[x][y];
    dfs(x,0);
    for(int i=1;i<=n;++i)
        a[i].ft=(bb[i]?0:-g[i]),a[i].sd=i,bb[i]=0;
    sort(a+1,a+n+1);
    for(int i=1;i<=n;++i){
        int j=i;
        while(j<=n&&a[j+1].ft==a[i].ft)++j;
        for(int k=i;k<=j;++k)
            f[x][a[k].sd]=i;
        i=j;
    }
    return f[x][y];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C;
    cin>>n;
    int lx,ly,opx,opy,r;
    for(int i=1;i<n;++i)cin>>lx>>ly,++ru[lx],++ru[ly],add(lx,ly),add(ly,lx);
    dfss(1);
    if(C==1){
        int rt=0;
        for(int i=1;i<=n;++i)
            if(ru[i]!=1)rt=i;
        cin>>T;
        while(T--){
            cin>>lx>>ly>>opx>>opy>>r;
            if(opx&&opy){
                int ccc=dep[lx]+dep[ly]-2*dep[getlca(lx,ly)]+1;
                if(ccc==1)cout<<1<<'\n';
                else if(ccc==2){
                    if(r==1)cout<<2<<'\n';
                    else cout<<4<<'\n';
                }else{
                    if(r==1)cout<<3<<'\n';
                    else if(r==2)cout<<7<<'\n';
                    else cout<<9<<'\n';
                }
                continue;
            }
            if(opx||opy){
                int ccc=dep[lx]+dep[ly]-2*dep[getlca(lx,ly)]+1;
                if(!opx){
                    if(r==1)cout<<1<<'\n';
                    else if(r==2)cout<<(lx==rt?ccc:(1+(ly!=lx)))<<'\n';
                    else cout<<ccc<<'\n';
                }
                if(!opy){
                    if(r==1)cout<<1<<'\n';
                    else if(r==2)cout<<(ly==rt?ccc:(1+(lx!=ly)))<<'\n';
                    else cout<<ccc<<'\n';
                }
                continue;
            }
            if(lx!=rt){
                if(ly==lx)cout<<(r>=1)<<'\n';
                else if(ly==rt)cout<<(r>=2)<<'\n';
                else cout<<(r>=3)<<'\n';
            }else{
                if(ly==lx)cout<<(r>=1)<<'\n';
                else cout<<(r>=2)<<'\n';
            }
        }
        return 0;
    }
    if(C==2){
        cin>>T;
        while(T--){
            cin>>lx>>ly>>opx>>opy>>r;
            if(opx&&opy){
                cout<<dep[lx]+dep[ly]-2*dep[getlca(lx,ly)]+1<<'\n';
                continue;
            }
            if(opx||opy){
                cout<<1<<'\n';
                continue;
            }
            cout<<(lx==ly)<<'\n';
        }
        return 0;
    }
    cin>>T;
    while(T--){
        cin>>lx>>ly>>opx>>opy>>r;
        int anss=0;
        if(opx){
            ri=0;
            int x=lx;
            while(x)bb[x]=1,x=faa[x];
            x=ly;
            while(!bb[x])duii[++ri]=x,x=faa[x];
            int y=lx;
            while(y!=faa[x])duii[++ri]=y,y=faa[y];
            x=lx;
            while(x)bb[x]=0,x=faa[x];
        }else duii[ri=1]=lx;
        if(opy){
            rj=0;
            int x=lx;
            while(x)bb[x]=1,x=faa[x];
            x=ly;
            while(!bb[x])duij[++rj]=x,x=faa[x];
            int y=lx;
            while(y!=faa[x])duij[++rj]=y,y=faa[y];
            x=lx;
            while(x)bb[x]=0,x=faa[x];
        }else duij[rj=1]=ly;
        for(int i=1;i<=ri;++i)
        for(int j=1;j<=rj;++j)
            if(getval(duii[i],duij[j])<=r)++anss;
        cout<<anss<<'\n';
    }
}