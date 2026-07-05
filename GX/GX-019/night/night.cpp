#include<cstdio>
using namespace std;

const int nn=255;
const int n2=nn<<1;
const int n4=nn<<1;

long long minn(long long,long long);
long long maxx(long long,long long);

int n,m;
int a[nn],b[nn];
bool ans1;
int ans2[nn],ans2x;

void work01();
bool solve01(int);

void workA();
bool solve1(int);
bool solve2(int);
int c1[n4],c2[n4],c3[n4];
bool solve3(int,int,int,int);
bool solve4(int,int,int,int);

void work10();
int ans10[n4];

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int qc,qt;
    scanf("%d%d",&qc,&qt);

//    if(7<=qc&&qc<=11)
//    {
//        while(qt--) work10();
//        return 0;
//    }

    if(qc==1||qc==2)
    {
        while(qt--) work01();
        return 0;
    }

    while(qt--) workA();

    return 0;
}

void work01()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);

    if(n==m)
    {
        bool ans01=1;
        for(int i=1;i<=n;i++)
        {
            if(a[i]!=b[i]){ans01=0;break;}
        }
        if(ans01) puts("Yes");
        else puts("No");
        putchar('\n');
        return;
    }

    for(int w=0;w<(1<<n-m);w++)
    {
        if(solve01(w)) return;
    }

    puts("No");

    return;
}
bool solve01(int w)
{
    int head=n+1,tail=n;
    for(int i=1;i<=n;i++) c1[++tail]=a[i];
    for(int i=0;i<n-m;i++)
    {
        if(w&(1<<i))
        {
            c1[++tail]=c1[head]^c1[head+1];
            head+=2;
        }
        else
        {
            c1[--head]=c1[tail]^c1[tail-1];
            tail-=2;
        }
    }

    for(int j=1;j<=m;j++)
    {
        if(b[j]!=c1[head]) return 0;
        head++;
    }

    puts("Yes");
    for(int i=0;i<n-m;i++)
    {
        if(w&(1<<i)) printf("1 ");
        else printf("2 ");
    }
    putchar('\n');

    return 1;
}

void workA()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);

    for(int i=0;i<=n-m;i++)
    {
        bool bo=solve1(i);
        if(bo)
        {
            puts("Yes");
            for(int qw=1;qw<=ans2x;qw++) printf("%d ",ans2[qw]);
            putchar('\n');
            ans2x=0;
            return;
        }
    }
    for(int i=0;i<=n-m;i++)
    {
        bool bo=solve2(i);
        if(bo)
        {
            puts("Yes");
            for(int qw=1;qw<=ans2x;qw++) printf("%d ",ans2[qw]);
            putchar('\n');
            ans2x=0;
            return;
        }
    }

    puts("No");

    return;
}
bool solve1(int x)
{
    int head=n+1,tail=n;
    for(int i=1;i<=n;i++) c1[++tail]=a[i];
    for(int i=x;i;i--)
    {
        c1[++tail]=c1[head]^c1[head+1];
        head+=2;
        ans2[++ans2x]=1;
    }
//    printf("solve1-OK1 x=%d head=%d,tail=%d,ans2x=%d\n",x,head,tail,ans2x);//

    for(int i=head-m;i<=head;i++)
    {
        for(int j=head;j<=tail;j++) c2[j]=c1[j];
        for(int j=i,cnt=1;cnt<=m;j++,cnt++) c3[j]=b[cnt];
        int jie=ans2x;
        bool bo=solve3(head,tail,i,i+m-1);
        if(bo) return 1;
        ans2x=jie;
    }

    ans2x=0;
    return 0;
}
bool solve2(int x)
{
    int head=n+n+1,tail=n;
    for(int i=1;i<=n;i++) c1[++tail]=a[i];
    for(int i=x;i;i--)
    {
        c1[--head]=c1[tail]^c1[tail-1];
        tail-=2;
        ans2[++ans2x]=2;
    }

    for(int i=tail+1;i>=tail-m+1;i--)
    {
        for(int j=head;j<=tail;j++) c2[j]=c1[j];
        for(int j=i,cnt=1;cnt<=m;j++,cnt++) c3[j]=b[cnt];
        int jie=ans2x;
        bool bo=solve4(head,tail,i,i+m-1);
        if(bo) return 1;
        ans2x=jie;
    }

    ans2x=0;
    return 0;
}
bool solve3(int l,int r,int x,int y)
{
    while(r-l>=y-x&&x<l)
    {
        c2[--l]=c2[r]^c2[r-1];
        r-=2;
        ans2[++ans2x]=2;
        while(r-l>=y-x&&c2[l]!=c3[l])
        {
            c2[--l]=c2[r]^c2[r-1];
            r-=2;
            ans2[++ans2x]=2;
            c2[++r]=c2[l]^c2[l+1];
            l+=2;
            ans2[++ans2x]=1;
            c2[--l]=c2[r]^c2[r-1];
            r-=2;
            ans2[++ans2x]=2;
        }
    }
    if(r-l<y-x) return 0;
//    printf("solve3-OK1 l=%d,r=%d,x=%d,y=%d ans2x=%d\n",l,r,x,y,ans2x);//

    for(int i=l,j=x,now;j<=y;j++,i++)
    {
        if(i>r)  return 0;
        now=c2[i];
        if(i!=j)
        {
            if(i+3>r) return 0;
            now^=c2[++i];now^=c2[++i];now^=c2[++i];
        }
        while(now!=c3[j]&&i+3<=r)
        {
            now^=c2[++i];now^=c2[++i];now^=c2[++i];
        }
        if(now!=c3[j]) return 0;

        if(j==y&&i<r)
        {
            while(i<r)
            {
                now^=c2[++i];now^=c2[++i];now^=c2[++i];
            }
            if(now!=c3[j]||i>r) return 0;
        }

        ans10[j]=i;
    }

    for(int i=y;i>=x;i--)
    {
        if(ans10[i]==i) continue;
        int jie=ans10[i]-maxx(ans10[i-1],i-1)-3;
        ans2[++ans2x]=2;ans2[++ans2x]=2;
        while(jie>1)
        {
            jie-=3;
            ans2[++ans2x]=1;ans2[++ans2x]=2;ans2[++ans2x]=2;
        }
    }
    for(int i=x;i<=y;i++)
    {
        if(ans10[i]==i) continue;
        ans2[++ans2x]=1;
    }

    return 1;
}
bool solve4(int l,int r,int x,int y)
{
    while(r-l>=y-x&&r<y)
    {
        c2[++r]=c2[l]^c2[l+1];
        l+=2;
        ans2[++ans2x]=1;
        while(r-l>=y-x&&c2[r]!=c3[r])
        {
            c2[++r]=c2[l]^c2[l+1];
            l+=2;
            ans2[++ans2x]=1;
            c2[--l]=c2[r]^c2[r-1];
            r-=2;
            ans2[++ans2x]=2;
            c2[++r]=c2[l]^c2[l+1];
            l+=2;
            ans2[++ans2x]=1;
        }
    }
    if(r-l<y-x) return 0;

    for(int i=l,j=r;i<j;i++,j--) c2[i]^=c2[j]^=c2[i]^=c2[j];
    for(int i=x,j=y;i<j;i++,j--) c3[i]^=c3[j]^=c3[i]^=c3[j];

    for(int i=l,j=x,now;j<=y;j++,i++)
    {
        if(i>r)  return 0;
        now=c2[i];
        if(i!=j)
        {
            if(i+3>r) return 0;
            now^=c2[++i];now^=c2[++i];now^=c2[++i];
        }
        while(now!=c3[j]&&i+3<=r)
        {
            now^=c2[++i];now^=c2[++i];now^=c2[++i];
        }
        if(now!=c3[j]) return 0;

        if(j==y&&i<r)
        {
            while(i<r)
            {
                now^=c2[++i];now^=c2[++i];now^=c2[++i];
            }
            if(now!=c3[j]||i>r) return 0;
        }

        ans10[j]=i;
    }

    for(int i=y;i>=x;i--)
    {
        if(ans10[i]==i) continue;
        int jie=ans10[i]-maxx(ans10[i-1],i-1)-3;
        ans2[++ans2x]=2^3;ans2[++ans2x]=2^3;
        while(jie>1)
        {
            jie-=3;
            ans2[++ans2x]=1^3;ans2[++ans2x]=2^3;ans2[++ans2x]=2^3;
        }
    }
    for(int i=x;i<=y;i++)
    {
        if(ans10[i]==i) continue;
        ans2[++ans2x]=1^3;
    }
}

void work10()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);

    ans1=1;
    for(int j=1,i=1,now;j<=m;j++,i++)
    {
        if(i>n){ans1=0;break;}
        now=a[i];
        if(i!=j)
        {
            if(i+3>n){ans1=0;break;}
            now^=a[++i];
            now^=a[++i];
            now^=a[++i];
        }
        while(now!=b[j]&&i+3<=n)
        {
            now^=a[++i];
            now^=a[++i];
            now^=a[++i];
        }
        if(now!=b[j]){ans1=0;break;}

        if(j==m&&i<n)
        {
            while(i<n)
            {
                now^=a[++i];
                now^=a[++i];
                now^=a[++i];
            }
            if(now!=b[j]||i!=j){ans1=0;break;}
        }

        ans10[j]=i;
    }

    if(!ans1){puts("No");return;}

    puts("Yes");
    for(int i=m;i;i--)
    {
        if(ans10[i]==i) continue;
        int jie=ans10[i]-ans10[i-1]-3;
        printf("2 2 ");
        while(jie>1) jie-=3,printf("1 2 2 ");
    }
    for(int i=1;i<=m;i++)
    {
        if(ans10[i]==i) continue;
        printf("1 ");
    }
    putchar('\n');

    return;
}

long long minn(long long x,long long y)
{
    return (x<y?x:y);
}
long long maxx(long long x,long long y)
{
    return (x>y?x:y);
}
