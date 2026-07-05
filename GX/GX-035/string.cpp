#include<bits/stdc++.h>
using namespace std;
int c,t;
long long n,k;
long long sum[2000050],now,pre[2000005],dp[2000003],head,p;
long long o1,o0,f1;
bool h[2000003];
string s;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	int i;
	for(i=1;i<=2000000;i++)
    {
        sum[i]=sum[i-1]+i;
    }
	while(t--)
    {
        o1=o0=f1=now=p=0;
        cin>>n>>k;
        cin>>s;
        int u=s.size();
        for(i=0;i<u;i++)
        {
            if(o0==0&&s[i]=='1')
            {
                f1++;
            }
            if(s[i]=='0')
            {
                o0++;
            }
        }
        o1=u-o0;
		for(i=0;i<=20090;i++)
		{
			dp[i]=900000;
			h[i]=0;
		}
		head=0;
        if(o0==u)
        {
            now=sum[n]-1;
            if(now>k)
            {
                cout<<"Impossible"<<endl;
                continue;
            }
            dp[now]=u;
            queue<int>q;
            h[now]=1;
            q.push(now);
            while(!q.empty())
            {
                int a;
                a=q.front();
                q.pop();
                if(!h[a])
                {
                    continue;
                }
                h[a]=0;
                int y=a;
                int v=0;
                int g=1;
                while(y<=k)
                {
					if(y==a)
					{
						if((k-a)%(u-1)==0&&((k-a)/(u-1))+dp[y]<dp[k])
						{
							dp[k]=dp[y]+((k-a)/(u-1));
							head=((k-a)/(u-1));
							pre[k]=a;
							p=1;
						}
					}
                    else if(dp[y]>dp[a]+1+v)
                    {
                        dp[y]=dp[a]+1+v;
                        pre[y]=a;
                        h[y]=1;
                        if(y==k)
                        {
							p=0;
						}
                        q.push(y);
                    }
					v++;
                    y+=g;
                    if(g<u-1)
                    {
                        g++;
                    }
                }
            }
            if(p==1)
            {
				for(i=1;i<=head;i++)
				{
					cout<<0;
				}
			}
            cout<<s;
            for(i=pre[k];i!=now;i=pre[i])
            {
                cout<<1;
                int j,f=dp[i]-dp[pre[i]]-1;
                for(j=1;j<=f;j++)
                {
                    cout<<0;
                }
            }
            if(p==0)
            {
				cout<<1;
				int f=dp[k]-dp[pre[k]];
				for(i=1;i<=f;i++)
				{
					cout<<0;
				}
			}
			cout<<endl;
        }
    }
    return 0;
}

