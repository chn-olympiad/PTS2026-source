#include<cstdio>
#include<algorithm>
#include<cstring>
#include<deque>
typedef long long ll;
ll read()
{
    ll x=0,f=1;char ch=getchar();
    while(ch<48||ch>57){if(ch=='-')f=-1;ch=getchar();}
    while(48<=ch&&ch<=57){x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}

const int N=500;

int dir[N][N],step[N][N];

int dfs(int x,int y)
{
    if(dir[x][y]!=-1)
        return dir[x][y];

    if(x==0&&y==0)
        return -1;

    if(x>=2)
    {
        step[x][y]=1;
        return dir[x][y]=dfs(x-2,y+1);
    }

    if(y>=2)
    {
        step[x][y]=2;
        return dir[x][y]=dfs(x+1,y-2);
    }

    return dir[x][y]=-1;
}

void init()
{
    memset(dir,-1,sizeof(dir));

    dir[1][0]=0,dir[0][1]=1;//L&R

    for(int i=0;i<=300;i++)
        for(int j=0;j<=300;j++)
            dir[i][j]=dfs(i,j);
}

int n,m;

ll A[N],B[N];

namespace case1{

    void solve()
    {
        ll ans=0;

        for(int i=1;i<=n;i++)
            ans^=A[i];

        if(ans==B[1])
        {
            puts("Yes");

            for(int i=1;i<=n-m;i++)
                printf("2 ");

            putchar('\n');

            return;
        }

        puts("No");
    }
}

inline void put(int l,int r)
{
    while(step[l][r]>0)
    {
        printf("%d ",step[l][r]);

        if(step[l][r]==1)
            l-=2,r++;
        else
            l++,r-=2;
    }
}

namespace case2{

    ll sum[N];

    void solve()
    {
        sum[0]=0;

        for(int i=1;i<=n;i++)
            sum[i]=sum[i-1]^A[i];

        for(int i=0;i<=n;i++)
            for(int j=0;j<=n&&i+j<n;j++)
            {
                if(dir[i][j]==-1)
                    continue;

                ll x1=sum[i]^(sum[n]^sum[n-j]),x2=sum[n]^x1;

                if(dir[i][j]==0)
                {
                    if(dir[0][n-i-j]==-1)
                        continue;

                    if(dir[0][n-i-j]==0&&x2==B[1]&&x1==B[2])
                    {
                        puts("Yes");
                        put(i,j),put(0,n-i-j);
                        putchar('\n');
                        return;
                    }

                    if(dir[0][n-i-j]==1&&x1==B[1]&&x2==B[2])
                    {
                        puts("Yes");
                        put(i,j),put(0,n-i-j);
                        putchar('\n');
                        return;
                    }
                }
                else
                {
                    if(dir[n-i-j][0]==-1)
                        continue;

                    if(dir[n-i-j][0]==0&&x2==B[1]&&x1==B[2])
                    {
                        puts("Yes");
                        put(i,j),put(n-i-j,0);
                        putchar('\n');
                        return;
                    }

                    if(dir[n-i-j][0]==1&&x1==B[1]&&x2==B[2])
                    {
                        puts("Yes");
                        put(i,j),put(n-i-j,0);

                        putchar('\n');

                        return;
                    }
                }
            }

        puts("No");
    }
}

namespace caseBF{//YES

    std::deque<ll> q;

    void solve()
    {
        int len=1<<(n-m);

        for(int s=0;s<len;s++)
        {
            while(q.size())
                q.pop_back();

            for(int i=1;i<=n;i++)
                q.push_back(A[i]);

            for(int i=0;i<n-m;i++)//1 left 2 right -> 0 left 1 right
            {
                if((s>>i)&1)
                {
                    ll x=q.back(),y=0;
                    q.pop_back(),y=q.back();
                    q.pop_back();

                    q.push_front(x^y);
                }
                else
                {
                    ll x=q.front(),y=0;
                    q.pop_front(),y=q.front();
                    q.pop_front();

                    q.push_back(x^y);
                }
            }

            bool flag=1;

            for(int i=1;i<=m;i++)
            {
                ll x=q.front();q.pop_front();

                if(x!=B[i])
                {
                    flag=0;
                    break;
                }
            }

            if(flag)
            {
                puts("Yes");

                for(int i=0;i<n-m;i++)
                    printf("%d ",((s>>i)&1)+1 );

                putchar('\n');

                return;
            }
        }

        puts("No");
    }
}

namespace caseodd{

    ll sum[N],temp[N];

    int tot=0;

    void solve()
    {
        for(int i=1;i<=n;i++)
            sum[i]=sum[i-1]^A[i];

        if(dir[0][n-m+1]==1)
        {
            for(int i=1;i<=m-1;i++)
                temp[i]=A[i];

            temp[m]=sum[n]^sum[n-(n-m+1)];

            bool flag=1;

            for(int i=1;i<=m;i++)
            {
                if(temp[i]!=B[i])
                {
                    flag=0;
                    break;
                }
            }

            if(flag)
            {
                puts("Yes");
                put(0,n-m+1);
                putchar('\n');

                return;
            }
        }

        if(dir[1][n-m]==0)
        {
            for(int i=2;i<=m;i++)
                temp[i]=A[i];

            temp[1]=sum[1]^sum[n]^sum[n-(n-m)];

            bool flag=1;

            for(int i=1;i<=m;i++)
            {
                if(temp[i]!=B[i])
                {
                    flag=0;
                    break;
                }
            }

            if(flag)
            {
                puts("Yes");
                put(1,n-m);
                putchar('\n');

                return;
            }
        }

        puts("No");
    }
}

bool check_odd()
{
    if(n<3||m<3)
        return false;

    for(int i=1;i<=3;i++)
    {
        if(A[i]!=1||B[i]!=1)
            return false;
    }

    for(int i=4;i<=n;i++)
        if(A[i]&1)
            return false;

    for(int i=4;i<=m;i++)
        if(B[i]&1)
            return false;

    return true;
}

int tot=0;

void solve()
{
    n=read(),m=read();

    for(int i=1;i<=n;i++)
        A[i]=read();

    for(int i=1;i<=m;i++)
        B[i]=read();

    if(n==m)
    {
        for(int i=1;i<=n;i++)
        {
            if(A[i]!=B[i])
            {
                puts("No");
                return;
            }
        }

        puts("Yes");
        putchar('\n');
        return;
    }

    if(m==1)
    {
        case1::solve();
        return;
    }

    if(m==2)
    {
        case2::solve();
        return;
    }

    if(n<=16)
    {
        caseBF::solve();
        return;
    }

    if(check_odd())
    {
        caseodd::solve();
        return;
    }

    puts("No");
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c=read(),T=read();

    init();

    while(T--)
        solve();

    return 0;
}
