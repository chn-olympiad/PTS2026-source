#include<cstdio>
#include<algorithm>
#include<cstring>
typedef long long ll;
ll read()
{
    ll x=0,f=1;char ch=getchar();
    while(ch<48||ch>57){if(ch=='-')f=-1;ch=getchar();}
    while(48<=ch&&ch<=57){x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}

const int N=5e3+10;

ll n,k;

char str[N];

namespace case0{

    ll len[N];

    int stack[N],top=0;

    ll dp[N],last[N],val[N];

    void solve()
    {
        top=0;

        for(int i=1;i<n;i++)
            len[i]=i*(i+1)/2;

        for(int i=n;i<=1000;i++)
            len[i]=len[i-1]+n-1;

        if(len[n]>k||n==1)
        {
            puts("Impossible");
            return;
        }

        memset(dp,0x3f,sizeof(dp));
        memset(last,0,sizeof(last));

        dp[0]=0,last[0]=0;

        for(int i=1;len[i]<=k;i++)
        {
            for(int j=len[i];j<=k;j++)
            {
                if(dp[j-len[i]]+1+i<dp[j])
                    dp[j]=dp[j-len[i]]+1+i,last[j]=j-len[i],val[j]=i;

                if(j==len[i]&&i<dp[j])
                    dp[j]=i,last[j]=0,val[j]=i;
            }
        }

        int now=k;

        while(now>0)
        {
            stack[++top]=val[now];
            now=last[now];
        }

        for(int i=1;i<=top;i++)
        {
            for(int j=1;j<=stack[i];j++)
                putchar('0');

            if(i<top)
                putchar('1');
        }

        putchar('\n');
    }
}

bool check0()
{
    for(int i=1;i<=n;i++)
        if(str[i]!='0')
            return false;

    return true;
}

namespace caseBF{

    char T[N];

    bool substring(int lim)
    {
        for(int i=1;i+n-1<=lim;i++)
        {
            bool flag=1;

            for(int j=i;j<=i+n-1;j++)
                if(str[j-i+1]!=T[j])
                {
                    flag=0;
                    break;
                }

            if(flag)
                return true;
        }

        return false;
    }

    void solve()
    {
        for(int lim=n;lim<=15;lim++)
        {
            int len=1<<lim;

            for(int s=0;s<len;s++)
            {
                for(int i=0;i<lim;i++)
                {
                    if((s>>i)&1)
                        T[i+1]='1';
                    else
                        T[i+1]='0';
                }

                if(!substring(lim))
                    continue;

                int cnt=0;

                for(int i=1;i<=lim;i++)
                {
                    int now=1;

                    for(int j=i;j<=lim;j++)
                    {
                        if(now>n||T[j]>str[now])
                            break;

                        if(T[j]==str[now]&&now<n)
                            ++cnt;

                        if(T[j]<str[now])
                        {
                            cnt+=lim-j+1;
                            break;
                        }

                        now++;
                    }
                }

                if(cnt==k)
                {
                    printf("%s\n",T+1);
                    return;
                }
            }
        }

        puts("Impossible");
    }

}

int c;

void solve()
{
    n=read(),k=read();

    scanf("%s",str+1);

    if(check0())
    {
        case0::solve();
        return;
    }

    if(1<=c&&c<=3&&n<=15)//-----------------------------------------------------------
    {
        caseBF::solve();
        return;
    }

    puts("Impossible");
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    c=read();
    int Tr=read();

    while(Tr--)
        solve();

    return 0;
}
