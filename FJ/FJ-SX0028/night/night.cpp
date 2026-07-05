#include<bits/stdc++.h>
using namespace std;
constexpr int N=255;
int T,n,m,a[N],b[N],pre[N],suf[N];
bool func(int l,int r)
{
    for(;l+r>1;)
    {
        if(l>=r) printf("1 "),l-=2,r++;
        else printf("2 "),r-=2,l++;
    }
    return l;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%*d%d",&T);
    for(;T--;)
    {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        if(n<=16)
        {
            bool OK=0;
            for(int i=0;i<1<<(n-m);i++)
            {
                deque<int> q;
                for(int j=1;j<=n;j++) q.push_back(a[j]);
                for(int k=0;k<n-m;k++)
                    if(~(i>>k)&1)
                    {
                        int x=q.front();q.pop_front();
                        x^=q.front();q.pop_front();
                        q.push_back(x);
                    }
                    else
                    {
                        int x=q.back();q.pop_back();
                        x^=q.back();q.pop_back();
                        q.push_front(x);
                    }
                bool flg=1;
                for(int j=1;j<=m;j++)
                {
                    flg&=q.front()==b[j];
                    q.pop_front();
                }
                if(flg)
                {
                    printf("Yes\n");
                    for(int k=0;k<n-m;k++)
                        printf("%d ",((i>>k)&1)+1);
                    printf("\n");
                    OK=1;
                    break;
                }
            }
            if(!OK) printf("No\n");
        }
        else if(m==1)
        {
            int x=0;
            for(int i=1;i<=n;i++) x^=a[i];
            if(x==b[1])
            {
                printf("Yes\n");
                for(int i=1;i<n;i++) printf("1 ");
                printf("\n");
            }
            else printf("No\n");
        }
        else if(m==2)
        {
            suf[n+1]=0;
            for(int i=1;i<=n;i++) pre[i]=pre[i-1]^a[i];
            for(int i=n;i>=1;i--) suf[i]=suf[i^1]^a[i];
            bool OK=0;
            for(int i=0;i<n;i++)
            {
                for(int j=n+1;j>i+1;j--)
                {
                    if(i==0&&j==n+1) continue;
                    if(i==1&&j==n) continue;
                    if(i-j-1==3) continue;
                    int x=0,y=0;
                    for(int k=1;k<=i;k++) x^=a[k];
                    for(int k=j;k<=n;k++) x^=a[k];
                    for(int k=i+1;k<j;k++) y^=a[k];
                    int p=i+(n-j+1)*2,q=i-j-1;
                    int b=0;
                    if(p%3==2) b^=1;
                    if(q%3==2) b^=1;
                    if(b) swap(b[1],b[2]);
                    if(b[1]==x&&b[2]==y)
                    {
                        printf("Yes\n");
                        if(func(i,n-j+1)) func(0,i-j-1);
                        else func(i-j-1,0);
                        OK=1;
                        break;
                    }
                }
                if(OK) break;
            }
            if(!OK) printf("No\n");
        }
        else printf("No\n");
    }
    return 0;
}