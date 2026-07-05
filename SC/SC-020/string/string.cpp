#include<bits/stdc++.h>
using namespace std;

int c,T,n,k;
string s;

int check(int m,int x)
{
    int tot=0,flag=0;
    for(int l=0;l<m;l++)
        for(int r=l;r<m;r++)
            if(((x>>r)&1)>s[r-l]-'0')
                break;
            else if(((x>>r)&1)<s[r-l]-'0')
            {
                tot+=m-r;
                break;
            }
            else if(r-l+1==n)
            {
                flag=1;
                break;
            }
            else
                ++tot;
    return tot==k&&flag;
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>k>>s;
        if(c>=4&&c<=6)
        {
            k-=n*(n+1)/2-1;
            if(k<0)
                cout<<"Impossible\n";
            else
            {
                int ans=1e9;
                for(int i=0;(n-1)*i<=k;i++)
                {
                    int m=k-(n-1)*i,p=n-1,now=i;
                    while(m>0)
                    {
                        while(m<p*(p+1)/2)
                            --p;
                        m-=p*(p+1)/2;
                        now+=p+1;
                    }
                    ans=min(ans,now);
                }
                for(int i=0;(n-1)*i<=k;i++)
                {
                    int m=k-(n-1)*i,p=n-1,now=i;
                    while(m>0)
                    {
                        while(m<p*(p+1)/2)
                            --p;
                        m-=p*(p+1)/2;
                        now+=p+1;
                    }
                    if(ans==now)
                    {
                        int m=k-(n-1)*i,p=n-1;
                        cout<<s;
                        while(i--)
                            cout<<0;
                        while(m>0)
                        {
                            while(m<p*(p+1)/2)
                                --p;
                            m-=p*(p+1)/2;
                            cout<<1;
                            for(int x=0;x<p;x++)
                                cout<<0;
                        }
                        break;
                    }
                }
                cout<<"\n";
            }
            continue;
        }
        int flag=1;
        for(int i=n;i<=15&&flag;i++)
            for(int j=0;j<1<<i&&flag;j++)
                if(check(i,j))
                {
                    flag=0;
                    for(int k=0;k<i;k++)
                        cout<<((j>>k)&1);
                    cout<<"\n";
                }
        if(flag)
            cout<<"Impossible\n";
    }
}