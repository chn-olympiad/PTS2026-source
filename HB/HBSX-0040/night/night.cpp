#include<cstdio>
using namespace std;
const int N=300;
const int M=600;

int maxn;
int a[N],b[N],c[M],path[N];

void read()
{
    return ;
}

template <typename T,typename ...Args>
void read(T &x,Args &...args)
{
    x=0;
    char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9')
    {
        x=x*10+ch-'0';
        ch=getchar();
    }
    read(args...);
}

bool check(int l,int r)
{
    for(int i=l,j=1;i<=r;i++,j++)
    {
        if(b[j]!=c[i]) return false;
    }
    return true;
}

bool dfs(int x,int l,int r)
{
    if(x>maxn)
    {
        if(check(l,r)) return true;
        return false;
    }
    int tmp=0;
    tmp=c[r+1];
    c[r+1]=c[l]^c[l+1];
    if(dfs(x+1,l+2,r+1))
    {
        path[x]=1;
        return true;
    }
    c[r+1]=tmp;
    tmp=c[l-1];
    c[l-1]=c[r]^c[r-1];
    if(dfs(x+1,l-1,r-2))
    {
        path[x]=2;
        return true;
    }
    c[l-1]=tmp;
    return false;
}

void solve1(int n,int x)
{
    int y=0;
    for(int i=1;i<=n;i++) y^=a[i];
    if(y==x)
    {
        puts("Yes");
        for(int i=1;i<n;i++) putchar('1'),putchar(' ');
        putchar('\n');
    }
    else puts("No");
}

void solve()
{
    int n,nn,m;
    read(n,m);
    for(int i=1;i<=n;i++) read(a[i]);
    for(int i=1;i<=m;i++) read(b[i]);
    if(m==1)
    {
        solve1(n,b[1]);
        return ;
    }
    nn=n<<1;
    maxn=n-m;
    for(int i=n+1;i<=nn;i++) c[i]=a[i-n];
    if(dfs(1,n+1,nn))
    {
        puts("Yes");
        for(int i=1;i<=maxn;i++) printf("%d ",path[i]);
        putchar('\n');
    }
    else puts("No");
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int abc,t;
    read(abc,t);
    while(t)
    {
        solve();
        t--;
    }
    return 0;
}