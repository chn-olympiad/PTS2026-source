#include<bits/stdc++.h>
namespace xcy{
const int MAXN=255;
typedef long long ll;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define ppb pop_back
#define vc std::vector
ll a[MAXN],b[MAXN],tmp[MAXN],t,n,m,i,j,k,l,r;

inline void fr(ll &X){X=0;ll A=1;char C=getchar();while(!isdigit(C)&&C!='-')C=getchar();if(C=='-')A=-1,C=getchar();while(isdigit(C))X=X*10+C-'0',C=getchar();X*=A;}
inline void out(const ll X){if(!X)return;out(X/10);putchar(X%10+'0');}
inline void fo(ll X,char C=' '){if(!X)putchar('0');if(X<0)putchar('-'),X=-X;out(X),putchar(C);}

int mian()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    fr(t),fr(t);while(t--){fr(n),fr(m);
    for(i=1;i<=n;++i)fr(a[i]);for(i=1;i<=m;++i)fr(b[i]);
    if(m==1)
    {
        for(i=1,j=0;i<=n;++i)j^=a[i];if(j!=b[1])puts("No");
        else{puts("Yes");for(i=1;i<=n-m;++i)fo(1,(i==n-m?'\n':' '));if(n==m)putchar('\n');}
        continue;
    }
    for(i=0;i<1<<(n-m);++i)
    {
        for(j=1;j<=n;++j)tmp[j+n]=a[j];l=n+1,r=2*n;
        for(j=1;j<=n-m;++j)if(!((i>>j-1)&1))
            tmp[++r]=tmp[l]^tmp[l+1],l+=2;
            else tmp[--l]=tmp[r]^tmp[r-1],r-=2;
        for(j=1;j<=m;++j,++l)if(tmp[l]!=b[j])goto nxt1;
        puts("Yes");for(j=1;j<=n-m;++j)fo((((i>>j-1)&1))+1,(j==n-m?'\n':' '));
        if(n==m)putchar('\n');goto nxt;nxt1:{}
    }
    puts("No");nxt:{}
    }return 0;
}}
int main(){return xcy::mian();}