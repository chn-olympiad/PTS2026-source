#include<bits/stdc++.h>
using namespace std;
const int maxn=205;
long long C,T,n,k,a[maxn],m,b[maxn];
bool dfs(int x)
{
    if(x>m)
    {
        int p=0;
        for(int i=1;i<=m-n+1;i++)
        {
            int pp=1;
            for(int j=1;j<=n;j++)
            if(a[j]!=b[i+j-1])
            {
                pp=0;
                break;
            }
            if(pp)
            {
                p=1;
                break;
            }
        }
        if(!p)return 0;
        long long s=0;
        for(int i=1;i<=m;i++)
        {
            for(int j=1;i+j-1<=m;j++)
            {
                if(b[i+j-1]>a[j])break;
                if(b[i+j-1]<a[j])
                {
                    s+=m-(i+j-1)+1;
                    break;
                }
                if(j==n)break;
                s++;
            }
        }
        if(s==k)return 1;
        return 0;
    }
    b[x]=0;
    if(dfs(x+1))return 1;
    b[x]=1;
    if(dfs(x+1))return 1;
    return 0;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        memset(a,-1,sizeof(a));
        cin>>n>>k;
        for(int i=1;i<=n;i++)
        {
            char c;
            cin>>c;
            a[i]=c-'0';
        }
        if(C<=3)
        {
            int p=0;
            for(int i=n;i<=15;i++)
            {
                m=i;
                if(dfs(1))
                {
                    for(int j=1;j<=i;j++)cout<<b[j];
                    cout<<"\n";
                    p=1;
                    break;
                }
            }
            if(!p)cout<<"Impossible\n";
        }
        else if(C<=6)
        {
        	long long s=n*(n+1)/2-1;
            if(s>k||n==1)cout<<"Impossible\n";
            else
            {
                s=k-s;
                for(int i=1;i<=n;i++)cout<<0;
                for(int i=1;i<=s;i++)cout<<10;
                cout<<"\n";
            }
		}
    }
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/
