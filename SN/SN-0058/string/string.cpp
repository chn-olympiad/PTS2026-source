//SN-0058 zhouyiran 
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=1e5;
int c, T, n, K, b[20], a[maxn], dp[maxn][2], pre[maxn], pos[maxn], lst[maxn];
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>K;
		string s, ans;
		cin>>s;
		if(c<=3)
		{
			for(int i=0;i<n;i++)
			{
				if(s[i]=='1') a[i+1]=a[i]*2+1;
				else a[i+1]=a[i]*2+0;
			}
			bool fl=0;
			for(int len=n;len<=15;len++)
			{
				for(int i=0;i<(1<<len);i++)
				{
					string s1;
					for(int j=1;j<=len;j++)
					{
						if(i>>(j-1)&1) s1=s1+'1', b[j]=b[j-1]*2+1;
						else s1=s1+'0', b[j]=b[j-1]*2;
					}
					bool flag=0;
					int cnt=0;
					for(int j=1;j<=len;j++)
					{
						for(int k=j;k<=len;k++)
						{
							if(k-j+1==n)
							{
								int sum=b[k]-b[j-1]*(1<<(k-j+1));
								if(sum==a[n]) flag=1;
								if(sum<a[n]) cnt++;	
							}
							else
							{
								int tmp=min(n, k-j+1);
								int sum1=b[j+tmp-1]-b[j-1]*(1<<tmp), sums=a[tmp];
								if(sum1==sums&&tmp==k-j+1) cnt++;
								if(sum1<sums) cnt++;
							}
						}
					}
					if(flag&&cnt==K)
					{
						fl=1;
						ans=s1;
						break;
					}
				}
				if(fl)
				{
					cout<<ans<<"\n";
					break;
				}
			}
			if(!fl) cout<<"Impossible"<<"\n";
			continue;
		}
		if(c>=4&&c<=6)
		{
			int tot=0;
			memset(dp, 0, sizeof(dp));
			memset(pos, 0, sizeof(pos));
			memset(lst, 0x3f3f3f3f, sizeof(lst));
			memset(pre, 0, sizeof(pre));
			for(int i=1;i<=K;i++)
			{
				int sum=0;
				for(int j=1;j<n;j++)
				{
					if(i-j+1>=0)
					sum+=i-j+1;
				}
				a[++tot]=sum;
				pos[sum]=i;
			}
			dp[0][0]=1;
			lst[0]=0;
			for(int i=0;i<=K;i++)
			{
				if(!dp[i][0]) continue;
				for(int j=1;j<=tot;j++)
				{
					if(i+a[j]>K) continue;
					if(pos[a[j]]>=n) dp[i+a[j]][1]=dp[i+a[j]][0]=1;
					else dp[i+a[j]][0]=1, dp[i+a[j]][1]|=dp[i][1];
					if(lst[i]+1+pos[a[j]]<lst[i+a[j]])
					{
						lst[i+a[j]]=lst[i]+1+pos[a[j]];
						pre[i+a[j]]=i;
					}
				}
			}
			if(!dp[K][1])
			{
				cout<<"Impossible"<<"\n";
				continue;
			}
			for(int i=K;i;i=pre[i])
			{
				for(int j=1;j<=pos[i-pre[i]];j++) cout<<0;
				if(pre[i]) cout<<1;
			}
			cout<<"\n";
			continue;
		}
	}
	return 0;
}
