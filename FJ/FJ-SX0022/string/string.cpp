#include<bits/stdc++.h>
namespace xcy{
const int MAXN=3005;
const int INF=0x3f3f3f3f;
const int MOD=37878691;
typedef int ll;
typedef long long lll;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define ppb pop_back
#define hs(I,J,K,L,O) ((((lll)I*(n+1)+J)*(m+1)+K)*2+L)*2+O
#define vc std::vector
ll s[205],to[205][2],ls[205],num[205],is[205][205],ch[205],qh,qt,t,n,m,i,j,k,l,o,w,x,y,z,ans,fl;lll f[(ll)5e7],g[(ll)5e7],res,ng;
struct Nd{ll i,j,k,l;Nd(const ll I=0,const ll J=0,const ll K=0,const ll L=0){i=I,j=J,k=K,l=L;}};
std::vector<ll>as;std::vector<Nd>q;

inline void fr(ll &X){X=0;ll A=1;char C=getchar();while(!isdigit(C)&&C!='-')C=getchar();if(C=='-')A=-1,C=getchar();while(isdigit(C))X=X*10+C-'0',C=getchar();X*=A;}
inline void out(const ll X){if(!X)return;out(X/10);putchar(X%10+'0');}
inline void fo(ll X,char C=' '){if(!X)putchar('0');if(X<0)putchar('-'),X=-X;out(X),putchar(C);}
inline ll rv(lll V,ll &I,ll &J,ll &K,ll &L)
    {ll O=V&1;V>>=1,L=V&1,V>>=1,K=V%(m+1),V/=m+1,J=V%(n+1),V/=n+1,I=V;return O;}
inline ll ins(const lll V,const lll X){ll I=V*1333331%MOD;
    while(f[I]!=V&&~f[I])++I;if(~f[I])return 0;f[I]=V,g[I]=X;return 1;}
inline lll get(const lll V){ll I=V*1333331%MOD;while(f[I]!=V&&~f[I])++I;return g[I];}
int mian()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    fr(t),fr(t);while(t--){fr(n),fr(m);ans=INF,fl=0;
    j=getchar();while(!isdigit(j))j=getchar();
    for(i=to[0][0]=to[0][1]=1,ls[1]=0;i<=n;++i)j-='0',s[i]=j,
        to[i][j]=i+1,ls[i+1]=to[ls[i]][j],to[i][j^1]=to[ls[i]][j^1],j=getchar();
    for(i=0;i<=1;++i)to[n+1][i]=to[ls[n+1]][i];
    for(i=0;i<=n;++i)ls[i]=ls[i+1]-1,to[i][0]=to[i+1][0]-1,to[i][1]=to[i+1][1]-1;ls[0]=0;
    memset(ch,0,sizeof(ch));memset(num,0,sizeof(num));memset(is,0,sizeof(is));
    for(i=0;i<=n;++i)
    {
        is[i][0]=1;for(j=1;j<=i&&j<n;++j){for(k=i,l=j;l;--k,--l)
            if(s[k]!=s[l])goto nxt;++num[i],is[i][j]=1;nxt:{}}
        for(k=0;k<n;++k)if(is[i][k]&&!is[to[i][0]][k+1]&&s[k+1])++ch[i];
    }
    memset(f,0xff,sizeof(f));q.clear();
    ins(hs(w,x,y,z,0),0),q.emb(hs(0,0,0,0,0)),qh=qt=0;while(qh<=qt){
        i=q[qh].i,j=q[qh].j,k=q[qh].k,l=q[qh].l;++qh;for(o=0;o<=1;++o)
        {
            x=to[j][o],y=k,z=(l|(x==n));if(!o)y+=ch[j];w=i+y+num[x];
            if(w>m||(!z&&w+(n-x)*y>m)||!ins(hs(w,x,y,z,0),hs(i,j,k,l,o)))continue;
            q.emb(w,x,y,z),++qt;if(w==m&&z){res=hs(w,x,y,z,o),fl=1;goto nxt1;}
        }
    }nxt1:{}
    if(!fl){puts("Impossible");continue;}as.clear();
    rv(res,i,j,k,l);while(i||j||k||l)res=get(hs(i,j,k,l,0)),as.emb(rv(res,i,j,k,l));
    while(as.size())putchar(as.back()+'0'),as.ppb();putchar('\n');//fo(qt,'\n');
    }return 0;
}}
int main(){return xcy::mian();}