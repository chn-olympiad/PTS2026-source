#include<bits/stdc++.h>
#define up(i,l,r) for(int i=(l);i<=(r);++i)
#define down(i,l,r) for(int i=(l);i>=(r);--i)
#define pi pair<int,int>
#define p1 first
#define p2 second
#define m_p make_pair
#define pb push_back
#define eb emplace_back
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0;short t=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')t=-1;ch=getchar();}
    while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*t;
}
const int p=998244353;
int n,f[5005][5005],siz[5005],res;
vector<int>E[5005];
int a[1<<13],b[1<<13],c[1<<13];
inline int add(int a,int b){if((a+=b)>=p)a-=p;return a;}
namespace Poly{
    const int G=3,Gi=332748118;
    inline int qp(int a,int b){
        int res=1;
        for(;b;b>>=1,a=a*1llu*a%p)if(b&1)res=res*1llu*a%p;
        return res;
    }
    int rev[1<<13],mul[2][1<<13];
    void init(){
        int n=12;
        up(op,0,1)for(int k=1;k<(1<<n);k<<=1){
            int v=qp(op?Gi:G,(p-1)/k/2);
            mul[op][k]=1;up(i,1,k-1)mul[op][k+i]=mul[op][k+i-1]*1llu*v%p;
        }
    }
    void ntt(int n,int *a,int op){
        up(i,1,(1<<n)-1)rev[i]=rev[i>>1]>>1|((i&1)<<n-1);
        up(i,0,(1<<n)-1)if(i<rev[i])swap(a[i],a[rev[i]]);
        for(int k=1;k<(1<<n);k<<=1)
            for(int i=0;i<(1<<n);i+=k<<1)
                up(j,i,i+k-1){
                    int x=a[j],y=a[j+k]*1llu*mul[op][k+j-i]%p;
                    a[j]=add(x,y),a[j+k]=add(x,p-y);
                }
        if(op){
            int iv=qp(1<<n,p-2);
            up(i,0,(1<<n)-1)c[i]=c[i]*1llu*iv%p;
        }
    }
    void conv(int n,int m){
        int k=0;while((1<<k)<n+m+1)k++;
        up(i,n+1,(1<<k)-1)a[i]=0;
        up(i,m+1,(1<<k)-1)b[i]=0;
        ntt(k,a,0),ntt(k,b,0);
        up(i,0,(1<<k)-1)c[i]=a[i]*1llu*b[i]%p;
        ntt(k,c,1);
    }
}
int pre[5005][5005],suf[5005][5005],s1[5005],s2[5005],len[5005],iv[5005];
void dfs(int u,int fa){
    siz[u]=1;vector<int>son;len[u]=1;
    for(int x:E[u])if(x!=fa)dfs(x,u),siz[u]+=siz[x],son.eb(x),len[u]=max(len[u],len[x]+1);
    up(j,0,len[u])f[u][j]=0;
    if(son.empty())return f[u][1]=1,void();
    pre[0][0]=1,s1[0]=0;
    up(i,0,(int)son.size()-2){
        s1[i+1]=s1[i]+len[son[i]];
        up(j,0,s1[i+1])pre[i+1][j]=0;
        up(j,0,s1[i])up(k,1,len[son[i]])
            pre[i+1][j+k]=(pre[i+1][j+k]+pre[i][j]*1llu*f[son[i]][k])%p;
    }
    suf[son.size()-1][0]=1,s2[son.size()-1]=0;
    down(i,(int)son.size()-1,1){
        s2[i-1]=s2[i]+len[son[i]];
        up(j,0,s2[i-1])suf[i-1][j]=0;
        up(j,0,s2[i])up(k,1,len[son[i]])
            suf[i-1][j+k]=(suf[i-1][j+k]+suf[i][j]*1llu*f[son[i]][k])%p;
    }
    up(i,0,(int)son.size()-1){
        up(j,0,s1[i])a[j]=pre[i][j];
        up(j,0,s2[i])b[j]=suf[i][j];
        Poly::conv(s1[i],s2[i]);
        up(j,1,len[son[i]])up(k,0,s1[i]+s2[i]){
            int val=f[son[i]][j]*1llu*j%p*c[k]%p*iv[j+k]%p;
            f[u][j+1]=add(f[u][j+1],val),res=(res+val*1llu*(siz[u]-siz[son[i]]-1))%p;
        }
    }
}
void slv(){
    n=read();up(i,1,n)E[i].clear();
    iv[1]=1;up(i,2,n)iv[i]=(p-iv[p%i])*1llu*(p/i)%p;
    up(i,1,n-1){
        int x=read(),y=read();
        E[x].eb(y),E[y].eb(x);
    }
    res=0,dfs(1,0);printf("%d\n",res);
}
int main(){
    freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
    int c=read(),t=read();Poly::init();while(t--)slv();
    return 0;
}