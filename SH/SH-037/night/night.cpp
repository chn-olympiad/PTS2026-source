#include <cstdio>
const int N=300;
int a[N*3],b[N],pre[N];
int ok_ans;
int ans[N];
void dfs(int step,int left,int right,int goal)
{
    if(right-left+1==goal)
    {
        int ok=1;
        for(int i=left,j=1;i<=right;i++,j++)
        {
            if(a[i]!=b[j])
            {
                ok=0;break;
            }
        }
        if(ok==1)
        {
            ok_ans=1;
        }
        return ;
    }

    if(ok_ans==1) return ;
    ans[step]=1;
    int x=a[left],y=a[left+1];
    int tmp=a[right+1];
    a[right+1]=x^y;
    dfs(step+1,left+2,right+1,goal);
    a[left]=x,a[left+1]=y,a[right+1]=tmp;

    if(ok_ans==1) return ;
    ans[step]=2;
    x=a[right],y=a[right-1];
    tmp=a[left-1];
    a[left-1]=x^y;
    dfs(step+1,left-1,right-2,goal);
    a[right]=x,a[right-1]=y,a[left-1]=tmp;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    if(c>=1 && c<=2)
    {
        while(T--)
        {
            ok_ans=0;
            int n,m;
            scanf("%d%d",&n,&m);
            for(int i=n-m+1;i<=n-m+n;i++)
            {
                scanf("%d",&a[i]);
            }
            for(int i=1;i<=m;i++)
            {
                scanf("%d",&b[i]);
            }
            dfs(1,n-m+1,n-m+n,m);
            if(ok_ans==1)
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                {
                    putchar(ans[i]+'0');
                    putchar(' ');
                }
                putchar('\n');
            }
            else
            {
                printf("No\n");
            }
        }
    }
    else if(c==3)
    {
        while(T--)
        {
            int n,m;
            scanf("%d%d",&n,&m);
            int sum=0;
            for(int i=1;i<=n;i++)
            {
                int tmp;
                scanf("%d",&tmp);
                sum^=tmp;
            }
            for(int i=1;i<=m;i++)
            {
                scanf("%d",&b[i]);
            }
            if(sum==b[1])
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                {
                    putchar('1');
                    putchar(' ');
                }
                putchar('\n');
            }
            else
            {
                printf("No\n");
            }
        }
    }
    else if(c==4)
    {
        while(T--)
        {
            int n,m;
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++)
            {
                scanf("%d",&a[i]);
                pre[i]=pre[i-1]^a[i];
            }
            for(int i=1;i<=m;i++)
            {
                scanf("%d",&b[i]);
            }
            int ok_ans=0;
            for(int i=1;i<=n;i++)
            {
                for(int j=i+2;j<=n;j++)
                {
                    if((pre[n]^pre[j-1]^pre[i])==b[1])
                    {
                        ok_ans=1;
                    }
                    if(ok_ans==1) break;
                }
                if(ok_ans==1) break;
            }
            if(ok_ans==1)
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)
                {
                    putchar('1');
                    putchar(' ');
                }
                putchar('\n');
            }
            else
            {
                printf("No\n");
            }
        }
    }
    return 0;
}
