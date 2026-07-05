#include<stdio.h>
int opid,tt,n,k;
bool f;char s[205],t[205];
long long cal(int len)
{
	if(len<n) return 0;bool fnd=0;
	for(int i=1;i+n-1<=len;i++)
	{
		bool ff=1;
		for(int j=i;j-i+1<=n;j++)
		if(t[j]!=s[j-i+1]){ff=0;break;}
		fnd|=ff;
	}if(!fnd) return 0;
	long long ans=0;
	for(int i=1;i<=len;i++)
	for(int j=i;j<=len;j++)
	{
		int cnt=0;
		for(int k=1;k<=n&&k<=j-i+1;k++)
		{
			if(t[i+k-1]<s[k]){cnt=1;break;}
			if(t[i+k-1]>s[k]){cnt=-1;break;}
		}if(cnt==1){ans++;continue;}
		if(cnt==-1) continue;
		if(j-i+1<n) ans++;
	}
	return ans;
}
void dfs(int wh)
{
	if(wh>15) return;
	t[wh]='0';if(cal(wh)==k)
	{f=1;printf("%s\n",t+1);return;}
	t[wh]='1';if(cal(wh)==k)
	{f=1;printf("%s\n",t+1);return;}
	t[wh]='1',dfs(wh+1);
	if(f) return;
	t[wh]='0';dfs(wh+1);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&opid,&tt);while(tt--)
	{
		scanf("%d%d%s",&n,&k,s+1);
		for(int i=0;i<=15;i++) t[i]=0;
		f=0,dfs(1);if(!f) printf("Impossible\n");
	}
}
