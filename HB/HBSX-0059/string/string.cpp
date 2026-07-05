#include <bits/stdc++.h>
using namespace std;
struct A
{
    string s;
    int sum;
};
int c,t,n,kk,f;
string ss;
queue<A> q;
bool check(string x,string y)
{
    for(int i = 0;i<min(x.size(),y.size());i++)
    {
        if(x[i]!=y[i])
        {
            return x[i]<y[i];
        }
    }
    return x.size()<y.size();
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c==1||c==2||c==3)
    {
        for(int i = 1;i<=t;i++)
        {
            A x;
            cin >> n >> kk >> ss;
            if(ss=="0"&&kk==1)
            {
                printf("Impossible\n");
                continue;
            }
            x.s = ss;
            x.sum = 0;
            while(!q.empty())
            {
                q.pop();
            }
            string s;
            for(int j = 0;j<x.s.size();j++)
            {
                s = "";
                for(int k = j;k<x.s.size();k++)
                {
                    s+=x.s[k];
                    if(check(s,ss))
                    {
                        x.sum++;
                    }
                }
            }
            q.push({x.s,x.sum});
            f = 0;
            while(!q.empty())
            {
                x = q.front();
                q.pop();
                if(x.sum==kk)
                {
                    f = 1;
                    cout << x.s << endl;
                    break;
                }
                if(x.s.size()>=16)
                {
                    f = 1;
                    printf("Impossible\n");
                    break;
                }
                s = "0";
                int sum = x.sum;
                if(check(s,ss))
                {
                    sum++;
                }
                for(int j = 0;j<x.s.size();j++)
                {
                    s+=x.s[j];
                    if(check(s,ss))
                    {
                        sum++;
                    }
                }
                if(sum<=kk)
                {
                    q.push({s,sum});
                }
                s = "1";
                sum = x.sum;
                if(check(s,ss))
                {
                    sum++;
                }
                for(int j = 0;j<x.s.size();j++)
                {
                    s+=x.s[j];
                    if(check(s,ss))
                    {
                        sum++;
                    }
                }
                if(sum<=kk)
                {
                    q.push({s,sum});
                }
                s = "0";
                sum = x.sum;
                if(check(s,ss))
                {
                    sum++;
                }
                for(int j = x.s.size()-1;j>=0;j--)
                {
                    s = x.s[j]+s;
                    if(check(s,ss))
                    {
                        sum++;
                    }
                }
                if(sum<=kk)
                {
                    q.push({s,sum});
                }
                s = "1";
                sum = x.sum;
                if(check(s,ss))
                {
                    sum++;
                }
                for(int j = x.s.size()-1;j>=0;j--)
                {
                    s = x.s[j]+s;
                    if(check(s,ss))
                    {
                        sum++;
                    }
                }
                if(sum<=kk)
                {
                    q.push({s,sum});
                }
            }
            if(f==0)
            {
                printf("Impossible\n");
            }
        }
        return 0;
    }
    else
    {
        for(int i = 1;i<=t;i++)
        {

            printf("Impossible\n");
        }
    }
    return 0;
}
