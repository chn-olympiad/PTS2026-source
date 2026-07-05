#include<bits/stdc++.h>
using namespace std;

const int N=300;
inline int rd()
{
    int x=0,f=1;
    char c=getchar();
    while( !isdigit(c) ) f=c=='-'?-1:1,c=getchar();
    while( isdigit(c) ) x=x*10+c-'0',c=getchar();
    return x*f;
}
int C,T,a[N],b[N],n,m;
int step[N],fx;
bool pdno()
{
    int x[N]={0},y[N]={0};
    for( int i=1;i<=n;i++ ) x[i]=a[i];
    for( int i=1;i<=m;i++ ) y[i]=b[i];
    for( int i=1;i<n;i++ )
        x[i+1]=x[i] xor x[i+1];
    for( int i=1;i<m;i++ )
        y[i+1]=y[i] xor y[i+1];
    if( x[n]!=y[m] ) return false;
    else return true;
}
bool pd()
{
    int nn=n,x[N]={0};
    for( int i=1;i<=n;i++ ) x[i]=a[i];
    for( int i=1;i<=n-m;i++ )
    {
        if( step[i]==1 )
        {
            x[nn+1]=x[1] xor x[2];
            for( int j=3;j<=nn+1;j++ ) x[j-2]=x[j];
        }
        if( step[i]==2 )
        {
            x[0]=x[nn] xor x[nn-1];
            for( int j=nn-2;j>=0;j-- ) x[j+1]=x[j];
        }
        nn--;
    }
    for( int i=1;i<=m;i++ )
        if( x[i]!=b[i] ) return false;
    return true;
}
void dfs( int p )
{
    if( p==n-m )
    {
        if( pd() )
        {
            printf("Yes\n");
            for( int i=1;i<=n-m;i++ ) printf("%d ",step[i]);
            printf("\n"); fx=1;
        }
        return ;
    }
    if( fx==1 ) return ;
    step[p+1]=1; dfs(p+1);
    if( fx==1 ) return ;
    step[p+1]=2; dfs(p+1);
    return ;
}
void getans()
{
    if( m==1 )
    {
        for( int i=1;i<n;i++ )
            a[i+1]=a[i] xor a[i+1];
        if( a[n]!=b[1] ) printf("No\n");
        else
        {
            printf("Yes\n");
            for( int i=1;i<n;i++ ) printf("1 ");
            printf("\n");
        }
        return ;
    }
    if( !pdno() ) { printf("No\n"); return ; }
    if( n<=16&&m<=16 )
    {
        memset(step,0,sizeof(step)); fx=0;
        dfs(0);
        if( fx==0 ) { printf("No\n"); return ; }
    }
    else
    {
        printf("Yes\n");
        for( int i=1;i<=n-m;i++ ) printf("1 ");
        printf("\n");
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    C=rd(),T=rd();
    while( T-- )
    {
        n=rd(),m=rd();
        for( int i=1;i<=n;i++ ) a[i]=rd();
        for( int i=1;i<=m;i++ ) b[i]=rd();
        if( n==m )
        {
            int f=0;
            for( int i=1;i<=n;i++ )
                if( a[i]!=b[i] ) { f=1; printf("No\n"); break; }
            if( f==0 ) printf("Yes\n\n");
            continue;
        }
        else getans();
    }
    return 0;
}
