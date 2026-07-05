bool M1;
#include<bits/stdc++.h>

#define ll long long
#define pc putchar
#define gc getchar
#define pir pair<int,int>
#define plr pair<ll,ll>
#define lowbit(x) ((x)&(-(x)))

using namespace std;

ll read(){
    ll w,f=1;char c;
    while((c=gc())>'9'||c<'0')
        if(c=='-')f=-1;
    w=c-'0';
    while((c=gc())>='0'&&c<='9')
        w=w*10+c-'0';
    return w*f;
}
signed NEV[108],NE;
void print(ll x){
    if(x==0)
        pc('0');
    if(x<0)
        pc('-'),x=-x;
    while(x)
        NEV[++NE]=x%10,x/=10;
    while(NE)
        pc(NEV[NE--]+'0');
}

const int N=5e3+5,mod=998244353;

struct edge{
    int v,nxt;
}e[N<<1];
int head[N],tott;
void adde(int u,int v){e[++tott]={v,head[u]},head[u]=tott;}

int f[N][N];

void add(int &x,int y){
    x=x+y>=mod?x+y-mod:x+y;
}

int len[N];
int g[2][N],h[N],x[N];

int sz[N];

int inv[N];
int qp(int xx,int y){
    int ans=1;
    for(int i=1;i<=y;i<<=1){
        if(i&y)
            ans=1ll*ans*xx%mod;
        xx=1ll*xx*xx%mod;
    }return ans;
}

int calc(int u,int faa){
    int ans=0,tot=0;len[u]=1;sz[u]=1;
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==faa)
            continue;
        add(ans,calc(v,u));
        len[u]=max(len[u],len[v]+1);
        sz[u]+=sz[v];
    }if(sz[u]==1){
        f[u][1]=1;
        return 0;
    }
    g[0][0]=1;
    for(int i=1;i<=sz[u];i++)
        g[0][i]=0;
    int totl=0;
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==faa)
            continue;
        ++tot;
        int _=tot&1;
        totl+=len[v];
        for(int j=max(0,tot-2);j<=totl;j++)
            g[_][j]=0;
        int tmp=totl-len[v],l=len[v];
        for(int k=1;k<=l;k++)
            if(f[v][k])
                for(int j=tot-1;j<=tmp;j++)
                    add(g[_][j+k],1ll*g[_^1][j]*f[v][k]%mod);
    }for(int i=1;i<=totl;i++)
        h[i]=g[tot&1][i];
    // for(int i=tot;i<=totl[tot];i++)
        // cout<<" "<<u<<" "<<i<<" "<<h[i]<<endl;
    // cerr<<u<<" "<<ans<<endl;
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==faa)
            continue;
        int tmp=totl-len[v],l=len[v];
        for(int j=0;j<=tmp;j++)
            x[j]=0;
        int c=1;
        for(int j=1;j<=l;j++)
            if(f[v][j]!=0){
                c=j;
                break;
            }
        int iv=qp(f[v][c],mod-2);
        for(int j=tot-1;j<=tmp;j++){
            int nw=h[j+c];
            for(int k=tot-1;k<j;k++)
                if(j+c-k<=5000&&j+c-k>=0&&f[v][j+c-k])
                    add(nw,mod-1ll*x[k]*f[v][j+c-k]%mod);
            x[j]=1ll*nw*iv%mod;
            // cout<<u<<" "<<v<<" "<<j<<" "<<x[j]<<endl;
        }
        for(int k=1;k<=l;k++)if(f[v][k]){
            for(int j=tot-1;j<=tmp;j++){
                int tmpp=1ll*f[v][k]*x[j]%mod*inv[k+j]%mod*k%mod;
                // cout<<v<<" "<<k<<" "<<j<<" "<<l<<" "<<tmp<<endl;
                add(f[u][k+1],tmpp);
                add(ans,1ll*tmpp*(sz[u]-sz[v]-1)%mod);
            }
        }
    }
    // cerr<<u<<" "<<ans<<endl;
    return ans;
}

bool M2;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
    cerr<<(&M1-&M2)/1024.0/1024.0<<endl;
    int c=read(),_T=read();
    inv[0]=inv[1]=1;
    for(int i=2;i<=5000;i++)
        inv[i]=qp(i,mod-2);
    while(_T--){
        int n=read();
        // cerr<<n<<endl;
        for(int i=1;i<n;i++){
            int u=read(),v=read();
            adde(u,v),adde(v,u);
        }memset(f,0,sizeof(f));
        print(calc(1,0)),pc('\n');
        // cerr<<len[1]<<endl;
        // for(int i=1;i<=n;i++){
        //     for(int j=1;j<=len[i];j++)
        //         print(f[i][j]),pc(' ');pc('\n');
        // }
        tott=0;
        for(int i=1;i<=n;i++)head[i]=0;
    }
    return 0;
}
