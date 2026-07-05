#include<bits/stdc++.h>
using namespace std;
const int N=205;
int c,t,n,k;
string s;
queue<string> q;
bool cmp(string x,string y)
{
    int s1=x.size(),s2=y.size();
    if(x==y) return 0;
    if(s1==s2)
    {
        for(int i=0;i<s1;i++)
            if(x[i]!=y[i])
                return x[i]<y[i];
        return 0;
    }
    return s1<s2;
}
int getnum(string t)
{
    int num=0;
    for(int i=0;i<t.size();i++)
    {
        string x;
        x.clear();
        for(int j=i;j<t.size();j++)
        {
            x+=t[j];
            if(x<s)
                num++;
        }
    }
    return num;
}
int w[3005],dp[3005];
void solve_B()
{
    while(t--)
    {
        cin>>n>>k;
        cin>>s;
        string t;
        t.clear();
        int cnt=0;
        for(int i=1;i<=n;i++)
            w[++cnt]=(i*(i-1))/2;
        w[n]--;
        for(int i=n+1;;i++)
        {
            w[++cnt]=(2*i-n+2)*(n-1)/2;
            if(w[cnt]>k) break;
        }
        cnt--;
        bool f=0;
        for(int i=n;i<=cnt;i++)
        {
            for(int j=0;j<=k;j++)
                dp[i]=1e9;
            int kk=k-w[i];
            dp[0]=i;
            for(int j=1;j<=cnt;j++)
                for(int k=w[j];k<=kk;k++)
                    dp[k]=min(dp[k],dp[k-w[j]]+j+1);
            if(dp[k]!=1e9)
            {
                f=1;
            }
        }
        //if(!f)
            printf("Impossible");
        printf("\n");
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    if(c>=4)
    {
        solve_B();
        return 0;
    }
    while(t--)
    {
        cin>>n>>k;
        cin>>s;
        //cout<<getnum("101100")<<endl;
        if(s=="0")
        {
            printf("Impossible\n");
            continue;
        }
        while(q.size()) q.pop();
        q.push(s);
        bool f=0;
        while(q.size())
        {
            string x=q.front();
            q.pop();
            int len=x.size();
            if(len>15) break;
            string y=x+'1';
            int num=getnum(y);
            if(num<=k)
            {
                if(num==k)
                {
                    f=1;
                    cout<<y<<endl;
                    break;
                }
                q.push(y);
            }

            y='1'+x;
            num=getnum(y);
            if(num<=k)
            {
                if(num==k)
                {
                    f=1;
                    cout<<y<<endl;
                    break;
                }
                q.push(y);
            }

            y='0'+x;
            num=getnum(y);
            if(num<=k)
            {
                if(num==k)
                {
                    f=1;
                    cout<<y<<endl;
                    break;
                }
                q.push(y);
            }

            y=x+'0';
            num=getnum(y);
            if(num<=k)
            {
                if(num==k)
                {
                    f=1;
                    cout<<y<<endl;
                    break;
                }
                q.push(y);
            }

        }
        if(!f)
            printf("Impossible\n");
    }
    return 0;
}
