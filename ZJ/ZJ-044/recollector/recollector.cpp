#include<bits/stdc++.h>
using namespace std;
const int xn=5e3+5,mod=998244353;
int T,s,ax[xn],bx[xn*2],cx[xn*2],fa[xn],de[xn],ed[xn],edw[xn],w[xn],w3[xn];
int ww(int x,int y){int kk=1;while(y){if(y&1)kk=1ll*kk*x%mod;x=1ll*x*x%mod,y>>=1;}return kk;}
struct op{
    int x,y;
    op(const int&aa=0,const int&bb=0):x(aa),y(bb){}
    op operator+(const op&aa)const{return op((x+aa.x)%mod,(y+aa.y)%mod);}
    op operator-(const op&aa)const{return op((x+mod-aa.x)%mod,(y+mod-aa.y)%mod);}
    op operator*(const op&aa)const{return op(1ll*x*aa.x%mod,(1ll*x*aa.y+1ll*aa.x*y)%mod);}
    op ni()const{int e=ww(x,mod-2);return op(e,1ll*(mod-e)*y%mod*e%mod);}
}dp[xn][xn],p1[xn],p2[xn],p3[xn];
template<typename T>inline void read(T &n){
    T w=1;n=0;char ch=getchar();
    while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
    while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
    n*=w;
}
void dfs1(int x){
    ed[x]=de[x],edw[x]=0,w[x]=1;
    for(int g=ax[x];g;g=bx[g])if(cx[g]!=fa[x]){
        fa[cx[g]]=x,de[cx[g]]=de[x]+1,dfs1(cx[g]),w[x]+=w[cx[g]];if(ed[cx[g]]>ed[x])ed[x]=ed[cx[g]],edw[x]=cx[g];
    }
}
void dfs2(int x){
    for(int g=ax[x];g;g=bx[g])if(cx[g]!=fa[x])dfs2(cx[g]);
    if(edw[x]){
        for(int h=1;h<=ed[x]-de[x]+1;h++)dp[x][h]=op();
        p1[0]=op(1,0);int kl=0;
        for(int g=ax[x];g;g=bx[g])if(cx[g]!=fa[x]){
            for(int h=0;h<=kl+ed[cx[g]]-de[cx[g]]+1;h++)p2[h]=op();
            for(int h=0;h<=kl;h++)for(int j=1;j<=ed[cx[g]]-de[cx[g]]+1;j++)p2[h+j]=p2[h+j]+p1[h]*dp[cx[g]][j];
            kl+=ed[cx[g]]-de[cx[g]]+1;
            for(int h=0;h<=kl;h++)p1[h]=p2[h];
        }
        for(int g=ax[x];g;g=bx[g])if(cx[g]!=fa[x]){
            for(int h=0;h<=kl;h++)p2[h]=p1[h];int e=ed[cx[g]]-de[cx[g]]+1;op ki=dp[cx[g]][e].ni();
            for(int h=kl-e;h>=0;h--){
                p3[h]=p2[h+e]*ki;
                for(int j=1;j<=e;j++)p2[h+j]=p2[h+j]-p3[h]*dp[cx[g]][j];
            }
            for(int j=1;j<=e;j++)dp[cx[g]][j]=dp[cx[g]][j]*op(1,w[x]-w[cx[g]]-1);
            for(int h=0;h<=kl-e;h++)for(int j=1;j<=e;j++)
                dp[x][j+1]=dp[x][j+1]+p3[h]*dp[cx[g]][j]*op(1ll*w3[h+j]*j%mod,0);
        }
    }
    else dp[x][1]=op(1,0);
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    read(T),read(T);
    while(T--){
        read(s);for(int g=1;g<=s;g++)ax[g]=0;
        for(int g=1;g<=s;g++)w3[g]=ww(g,mod-2);
        for(int g=1;g<s;g++){
            int o,i;read(o),read(i);
            bx[g*2-1]=ax[o],ax[o]=g*2-1,cx[g*2-1]=i,bx[g*2]=ax[i],ax[i]=g*2,cx[g*2]=o;
        }
        de[1]=1,dfs1(1);
        dfs2(1);
        op kl;
        for(int g=1;g<=ed[1]-de[1]+1;g++)kl=kl+dp[1][g];
        cout<<kl.y<<'\n';
    }
    return 0;
}