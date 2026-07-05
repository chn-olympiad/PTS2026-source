#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t;
int n,m;
char s[210];
int pre[6010][3010];
char b[210],bb[210];int flag=-1;
inline bool check(int len)
{
    int F=0;
    for(register int l=1;l+n-1<=len;l++)
    {
        int FF=1;
        for(register int i=l;i<=l+n-1;i++) if(b[i]!=s[i-l+1]){FF=0;break;}
        if(FF){F=1;break;}
    }
    if(!F) return 0;
    int sum=0;
    for(register int l=1;l<=len;l++)
        for(register int r=l;r<=len;r++)
        {
            int fl=1;
            for(register int i=l;i<=r;i++)
            {
                if(b[i]<s[i-l+1]) break;
                if(b[i]>s[i-l+1]){fl=0;break;}
                if(i-l+1>=n){fl=0;break;}
            }
            sum+=fl;
        }
    return (sum==m);
}
inline void dfs(int k)
{
    if(check(k-1))
    {
        if(flag==-1||flag>k-1)
        {
            flag=k-1;
            for(register int i=1;i<=k-1;i++) bb[i]=b[i];
        }
        return;
    }
    if(k>15) return;
    b[k]='0',dfs(k+1),b[k]='1',dfs(k+1),b[k]=0;
}
inline void print(int pos,int sum)
{
    if(!pos) return;
    int len=pos-pre[pos][sum]-1;
    if(pre[pos][sum]==0) len++;
    int ss=0;
    if(len<n) ss=len*(len+1)/2;
    else ss=(n-1)*n/2+(n-1)*(len-(n-1));
    for(register int i=1;i<=len;i++) putchar('0');
    if(pre[pos][sum]) putchar('1');
    print(pre[pos][sum],sum-ss);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--)
    {
        scanf("%d%d",&n,&m);
        for(register int i=1;i<=n;i++) cin>>s[i];
        if(c<=3){flag=-1,dfs(1);if(flag!=-1){for(register int i=1;i<=flag;i++) putchar(bb[i]);puts("");}else puts("Impossible");continue;}
        if(n==1){puts("Impossible");continue;}
        int sum=0;
        for(register int l=1;l<=n;l++)
            for(register int r=l;r<=n;r++)
            {
                int fl=1;
                for(register int i=l;i<=r;i++)
                {
                    if(s[i]<s[i-l+1]) break;
                    if(s[i]>s[i-l+1]){fl=0;break;}
                }
                if(l==1&&r==n) fl=0;
                sum+=fl;
            }
        if(sum>m){puts("Impossible");continue;}
        if(sum==m){for(register int i=1;i<=n;i++) cout<<s[i];puts("");continue;}
        if(n==2){for(register int i=1;i<=m;i++) putchar('0');puts("");continue;}
        for(register int i=0;i<=2*max(n,m);i++)
            for(register int j=0;j<=m;j++)
                pre[i][j]=-1;
        int ff=0;
        for(register int i=n;i<=2*max(n,m);i++)
        {
            if(sum+(n-1)*(i-n)<=m) pre[i][sum+(n-1)*(i-n)]=0;
            for(register int k=sum;k<=m;k++)
                for(register int j=i-1;j>=n;j--)
                {
                    int len=i-j-1;
                    int ss=0;
                    if(len<n) ss=len*(len+1)/2;
                    else ss=(n-1)*n/2+(n-1)*(len-(n-1));
                    if(k-ss>=0) if(pre[j][k-ss]!=-1){pre[i][k]=j;break;}
                }
            if(pre[i][m]!=-1){ff=1,print(i,m),puts("");break;}
        }
        if(!ff) puts("Impossible");
    }
    return 0;
}