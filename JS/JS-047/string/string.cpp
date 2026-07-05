#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,a[16],dp[16][16],flag,h[4004],ans[4004];
string s;
void dfs(int step,int lim)
{
	if(step==lim+1)
	{
		int maxn=0,cnt=0,sum=0;
		for(int i=1;i<=lim;i++)
		{
			cnt=0;
			for(int j=i;j<=lim;j++)
				if(a[j]==s[cnt+1]-'0') cnt++;
				else break;
			maxn=max(maxn,cnt);
		}
		if(maxn<n) return;
		dp[0][0]=1;
		for(int i=1;i<=lim;i++)
		{
			int len=0,flag=0;
			for(int j=i;j<=lim;j++)
			{
				if(a[j]==s[len+1]-'0');
				else if(a[j]==0&&s[len+1]=='1') flag=1;
				else if(flag==0) break;
				len++;
				if(len>=n&&flag==0) break;
				sum++;
			}
		}
		if(sum==k) flag=1;
		return;
	}
	if(flag==1) return;
	a[step]=0;
	dfs(step+1,lim);
	if(flag==1) return;
	a[step]=1;
	dfs(step+1,lim);
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;s=" "+s;
		if(c>=0&&c<=3)
		{
			flag=0;
			for(int len=1;len<=15;len++)
			{
				dfs(1,len);
				if(flag==1)
				{
					for(int j=1;j<=len;j++) cout<<a[j];
					puts("");
					break;
				}
			}
			if(flag==0) puts("Impossible");
		}
		else if(c>=4&&c<=6)
		{
			int cnt=0,lst=k,all=0;
			while(lst>0)
			{
				int now=0;
				while(now*(now+1)/2-min(0,(now-n+1)*(now-n+2)/2)<=lst&&now<=2*k) now++;
				if(now>2*k) break;
				now--;
				if(now<=0) break;
				h[++cnt]=now;all+=now+1;
				//cout<<lst<<" "<<now*(now+1)/2-max(0,(now-n+1)*(now-n+2)/2)<<"\n";
				lst-=(now*(now+1)/2-min(0,(now-n+1)*(now-n+2)/2));
			}
			all--;
			if(lst==0&&h[1]>=n)
			{
				cout<<all<<" ";
				for(int i=1;i<=cnt;i++)
				{
					for(int j=1;j<=h[i];j++) cout<<0;
					if(i<cnt) cout<<1;
				}
			}
			else puts("Impossible");
		}
	}
	return 0;
}
