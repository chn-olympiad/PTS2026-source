#include <bits/stdc++.h>
using namespace std;
string s,ans;
int k,c,t,n,x,p;
int cmp()
{
    int minn=100000000,num=0,f=p,best=0,t;
    for(int j=1;j<=n-1;++j)
    {
        f=p+(j-1)*(n-1);
        t=f;
        num=1-j;
        while(1)
            {
                x=1;
                num++;
                while(x*(x+1)/2<=f)
                    ++x;
                --x;
                f-=x*(x+1)/2;
                num+=x;
                if(!f)
                {
                    if(num<minn)
                    {
                        best=t;
                        minn=num;
                    }
                    break;
                }
            }
    }
    return best;
}
int check(string a)
{
    int lena=a.length(),sum=0;
    for(int l=1;l<=lena;++l)
    {
        for(int i=0;i+l<=lena;++i)
        {
            string m=a.substr(i,l);
            if(m<s)
                sum++;
        }
    }
    return sum;
}
queue<string> q;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    if(c<=3)
    {
        while(t--)
        {
            cin>>n>>k>>s;
            if(check(s)>k||s=="0")
            {
                cout<<"Impossible"<<"\n";
                continue;
            }
            int flag=0;
            while(!q.empty())
                q.pop();
            q.push(s);
            while(!q.empty())
            {
                ans=q.front();
                q.pop();
                int z=check(ans);
                if(z==k)
                {
                    cout<<ans<<"\n";
                    break;
                }
                else
                {
                    q.push(ans+"0");
                    q.push(ans+"1");
                    q.push("0"+ans);
                    q.push("1"+ans);
                    if(z>k)
                        flag++;
                    if(flag>=4*16*16*16*16)
                    {
                        cout<<"Impossible"<<"\n";
                        break;
                    }
                }
            }
        }
    }
    else if(c>=4&&c<=6)
    {
        while(t--)
        {
            cin>>n>>k>>s;
            if(n*(1+n)/2-1>k)
            {
                cout<<"Impossible"<<"\n";
                continue;
            }
            x=1,p=k;
            ans=s;
            p-=n*(1+n)/2-1;
            int cnt=p/(n-1);
            p%=(n-1);
            if(!p)
            {
                for(int i=1;i<=cnt;++i)
                    ans+="0";
                cout<<ans<<"\n";
                continue;
            }
            int good=cmp();
            cnt-=(good-p)/(n-1);
            for(int i=1;i<=cnt;++i)
                    ans+="0";
            while(1)
            {
                x=1;
                ans+="1";
                while(x*(x+1)/2<=good)
                    ++x;
                --x;
                good-=x*(x+1)/2;
                for(int i=1;i<=x;++i)
                    ans+="0";
                if(!good)
                {
                    cout<<ans<<"\n";
                    break;
                }
            }
        }
        return 0;
    }
    return 0;
}

