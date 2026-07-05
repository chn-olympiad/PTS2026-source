#include<bits/stdc++.h>
using namespace std;
const int INF=0x3f3f3f3f;
const int N=101100;

inline int read()
{
    int f=1,x=0; char ch=getchar();
    while(!isdigit(ch)) { if(ch=='-') f=-1;  ch=getchar(); }
    while(isdigit(ch))  { x=x*10+ch-'0';     ch=getchar(); }
    return f*x;
}

int n,m,a[N],b[N];

int A[N],l,r;
int ans[N],top;
bool dfs(int i)
{
    if(i>n-m)
    {
        for(int j=1;j<=m;j++)
          if(A[l+j-1]!=b[j])
            return false;
        return true;
    }
    ans[++top]=1;
    int A1=A[l],A2=A[l+1],A3=A[r+1];
    A[++r]=A[l]^A[l+1],l+=2;
    if(dfs(i+1)) return true;
    l-=2,A[l]=A1,A[l+1]=A2,A[r--]=A3;
    top--;

    ans[++top]=2;
    A1=A[l],A2=A[r-1],A3=A[r];
    A[--l]=A[r-1]^A[r],r-=2;
    if(dfs(i+1)) return true;
    r+=2,A[l++]=A1,A[r-1]=A2,A[r]=A3;
    top--;

    return false;
}

signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int qN=read(),qQ=read();
    while(qQ--)
    {
        n=read(),m=read();
        for(int i=1;i<=n;i++) a[i]=read();
        for(int i=1;i<=m;i++) b[i]=read();
        for(int i=1;i<=n;i++) A[i+n]=a[i];
        l=n+1,r=2*n;
        if(dfs(1))
        {
            puts("Yes");
            for(int i=1;i<=top;i++)
              printf("%d ",ans[i]);
            puts("");
        }
        else puts("No");

        memset(ans,0,sizeof(ans)); top=0;
        memset(A,0,sizeof(A)); l=r=0;
    }
    return 0;
}
