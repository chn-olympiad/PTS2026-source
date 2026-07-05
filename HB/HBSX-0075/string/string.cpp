#include<bits/stdc++.h>
using namespace std;
int c[205],u,n,k,t[205],tt[205];
string s;
void dfs(int x,int m)
{
    if(x==0)
    {
        int cnt=0,t=0;
        for(int i=1;i<=m;i++)
        {
            for(int j=i;j<=m;j++)
            {
                if(s[j-i+1]-'0'<c[j])break;
                if(s[j-i+1]-'0'>c[j])
                {
                    cnt+=m-j+1;
                    break;
                }
                if(j-i+1==n)
                {
                    t=1;
                    break;
                }
                cnt++;
            }
        }
        if(t&&cnt==k)
        {
            for(int i=1;i<=m;i++)cout<<c[i];
            cout<<'\n';
            u=1;
        }
        return;
    }
    c[x]=0;
    dfs(x-1,m);
    if(u)return;
    c[x]=1;
    dfs(x-1,m);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int id,T;
    cin>>id>>T;
    while(T--)
    {
        cin>>n>>k>>s;s=' '+s;
        int flag=1;
        for(int i=1;i<=n;i++)
            if(s[i]!='0')flag=0;
        if(id>=1&&id<=3)
        {
            u=0;
            for(int i=n;i<=15;i++)
            {
                dfs(i,i);
                if(flag)break;
            }
            if(!u)cout<<"Impossible\n";
            continue;
        }
        if(flag)
        {
            if(n*(n+1)/2-1>k)
            {
                cout<<"Impossible\n";
                continue;
            }
            int p=0,pp=0,l1=0,l2=0,kk=k;
            while(k)
            {
                for(int i=1;;i++)
                {
                    int c=i*(i+1)/2;
                    if(i>=n)c-=(i-n+1)*(i-n+2)/2;
                    if(c>k)
                    {
                        t[++p]=i-1;
                        l1+=i;
                        k-=i*(i-1)/2;
                        if(i>n)k+=(i-n)*(i-n+1)/2;
                        break;
                    }
                }
            }
            k=kk;
            while(k)
            {
                for(int i=1;;i++)
                {
                    int c=i*(i+1)/2;
                    if(i>=n)c-=(i-n+1)*(i-n+2)/2;
                    if(c>k)
                    {
                        tt[++pp]=i-1;l2+=i;
                        if(pp==1)
                        {
                            tt[1]--;l2--;
                            k-=(i-1)*(i-2)/2;
                            if(i>n)k+=(i-n-1)*(i-n)/2;
                            break;
                        }
                        k-=i*(i-1)/2;
                        if(i>n)k+=(i-n)*(i-n+1)/2;
                        break;
                    }
                }
            }
            if(l1<l2)
            {
                for(int i=1;i<p;i++)
                {
                    for(int j=1;j<=t[i];j++)cout<<0;
                    cout<<1;
                }
                for(int j=1;j<=t[p];j++)cout<<0;
            }
            else
            {
                for(int i=1;i<pp;i++)
                {
                    for(int j=1;j<=tt[i];j++)cout<<0;
                    cout<<1;
                }
                for(int j=1;j<=tt[pp];j++)cout<<0;
            }
            cout<<"\n";
        }
        cout<<"Impossible\n";
    }
    return 0;
}