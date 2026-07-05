#include <bits/stdc++.h>
using namespace std;
int c,t,n,k,s[300],w[300],flag=0;
int calc(int l,int r)
{
    for(int i=1;i<=n;i++)
        {
        if(l+i-1>r)return -1;
        if(w[l+i-1]>s[i])return 1;
        if(w[l+i-1]<s[i])return -1;
        }
    if(l+n-1<r)return 1;
    return 0;
}

bool check(int lim)
{
    int cs=0,ce=0;
    for(int i=1;i<=lim;i++)
        for(int j=i;j<=lim;j++)
            {
            int fl=calc(i,j);
            if(fl==-1)cs++;
            else if(fl==0)ce++;
            }
    return ce>0&&cs==k;
}

bool dfs(int x,int lim)
{
    if(flag)return 1;
    if(x==lim+1)
        {
        if(check(lim))
            {
            flag=1;
            for(int i=1;i<=lim;i++)printf("%d",w[i]);
            printf("\n");
            return 1;
            }
        return 0;
        }
    int fl=0;
    w[x]=0,fl|=dfs(x+1,lim);
    w[x]=1,fl|=dfs(x+1,lim);
    return fl;
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--)
        {
        scanf("%d%d",&n,&k);
        int sum=0;
        for(int i=1;i<=n;i++)scanf("%1d",&s[i]),sum+=s[i];
        if(0)
            {
            int ans=-1;
            for(int i=n;i<=1000;i++)
                {
                int sum=0;
                for(int j=1;j<n;j++)sum+=i-j+1;
                if(k==sum)ans=i;
                }
            if(ans==-1)printf("Impossible\n");
            else
                {
                for(int i=1;i<=ans;i++)printf("0");
                printf("\n");
                }
            }
        else if(n<=15)
            {
            int lim=n;
            flag=0;
            while(!dfs(1,lim)&&lim<=14)lim++;
            if(!flag)printf("Impossible\n");
            }
        }
    return 0;
}
