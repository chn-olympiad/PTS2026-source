#include<cstdio>
using namespace std;

const int nn=205;
const int mm=3003;
const int inf=0x3f3f3f3f;

long long minn(long long,long long);
long long maxx(long long,long long);

int n,m;
int a[nn];

void work04();
int f[mm],pre[mm];
void Print(int);

void work01();
bool solve1a(int);
bool solve1b(int,int);

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    int qc,qt;
    scanf("%d%d",&qc,&qt);

    if(1<=qc&&qc<=3)
    {
        while(qt--) work01();
        return 0;
    }
    if(4<=qc&&qc<=6)
    {
        while(qt--) work04();
        return 0;
    }

    return 0;
}

void work04()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)
    {
        char ch=getchar();
        while(ch!='0'&&ch!='1') ch=getchar();
        a[i]=(ch=='1');
//        printf("a[%d]=%d\n",i,a[i]);//
    }

    for(int i=0;i<mm;i++) f[i]=inf,pre[i]=0;
    for(int i=1,now=0;i<mm;i++)
    {
        now+=minn(i,n-1);
        if(now>m) break;
        if(i>=n)
        {
            f[now]=i;
            pre[now]=0;
        }

    }

    for(int i=1;i<m;i++)
    {
        for(int j=1,now=0;j<mm;j++)
        {
            now+=minn(j,n-1);
            if(i+now>m) break;
            if(f[i]+j+1<f[i+now]) f[i+now]=f[i]+j+1,pre[i+now]=i;
        }
    }

    if(f[m]==inf) puts("Impossible");
    else
    {
        Print(m);
        putchar('\n');
    }

    return;
}
void Print(int x)
{
    if(pre[x])
    {
        Print(pre[x]);
        putchar('1');
        for(int i=f[pre[x]]+2;i<=f[x];i++) putchar('0');
    }
    else for(int i=1;i<=f[x];i++) putchar('0');
    return;
}

void work01()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)
    {
        char ch=getchar();
        while(ch!='0'&&ch!='1') ch=getchar();
        a[i]=(ch=='1');
//        printf("a[%d]=%d\n",i,a[i]);//
    }

    bool ans01=0;
    for(int i=n;i<=15;i++)
    {
        ans01=solve1a(i);
        if(ans01) return;
    }

    puts("Impossible");

    return;
}
bool solve1a(int syj)
{
    for(int w=0;w<(1<<syj);w++)
    {
        if(solve1b(w,syj)) return 1;
    }
    return 0;
}
bool solve1b(int w,int len)
{
    int num=0;bool bo=0;
    for(int left=0;left<len;left++) for(int right=left;right<len;right++)
    {
        for(int i=1,cnt=left;i<=n&&cnt<=right;i++,cnt++)
        {
            if(a[i]!=((w>>cnt)&1))
            {
                if(a[i]) num++;
                break;
            }
            if(cnt==right&&i<n) num++;
            if(cnt==right&&i==n) bo=1;
        }
//        if(w==5&&len==4) printf(" w=%d,len=%d let=%d,right=%d num=%d\n",w,len,left,right,num);//
    }

    if(num==m&&bo)
    {
        for(int i=0;i<len;i++) printf("%d",(w>>i)&1);
        putchar('\n');
        return 1;
    }
    return 0;
}

long long minn(long long x,long long y)
{
    return (x<y?x:y);
}
long long maxx(long long x,long long y)
{
    return (x>y?x:y);
}
