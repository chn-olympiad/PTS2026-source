#include<bits/stdc++.h>
using namespace std;
int id;
int t[205],n,k,s[205],len,gd;
namespace Subtask1
{
	void dfs(int x)
	{
		if(gd) return;
		if(x>len)
		{
			int ok=0,ans=0;
			for(int i=1;i<=len;i++)
			{
				int dy=0;
				for(int j=i;j<=len;j++)
				{
					if(dy) ;
					else if(t[j]>s[j-i+1]) break;
					else if(t[j]<s[j-i+1]) dy=1;
					else if(j-i+1==n){ok=1;break;}
					ans++;
				}
			}
			if(ok&&ans==k)
			{
				gd=1;
				for(int i=1;i<=len;i++) printf("%d",t[i]);
				printf("\n");
			}
		}
		else
		{
			t[x]=0;
			dfs(x+1);
			t[x]=1;
			dfs(x+1);
		}
	}
	void solve()
	{
		for(len=n;len<=15;len++)
		{
			dfs(1);
			if(gd) break;
		}
		if(!gd) printf("Impossible\n");
		gd=0;
	}
};
namespace Subtask2
{
	int pre[3005],us[3005],f[3005];
	void print(int x)
	{
		if(x==k) return;
		print(pre[x]);
		if(pre[x]!=k) printf("1");
		for(int i=1;i<=us[x];i++) printf("0");
	}
	void solve()
	{
		for(int i=0;i<=k;i++) f[i]=1e9,pre[i]=us[i]=0;
		for(int j=n;;j++)
		{
			int c=(min(n-1,j)+1)*min(n-1,j)/2+max(0,j-(n-1))*(n-1);
			if(k-c<0) break;
			int to=k-c;
			if(f[to]>j-n)
			{
				f[to]=j-n;
				pre[to]=k;
				us[to]=j;
			}
		}
		for(int i=k;i>=1;i--)
		{
			for(int j=1;;j++)
			{
				int c=(min(n-1,j)+1)*min(n-1,j)/2+max(0,j-(n-1))*(n-1);
				if(i-c<0) break;
				int to=i-c;
				if(f[to]>f[i]+j+1)
				{
					f[to]=f[i]+j+1;
					pre[to]=i;
					us[to]=j;
				}
			}
		}
		if(f[0]==1e9){printf("Impossible\n");return;}
		print(0);
		printf("\n");
	}
};
void solve()
{
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++) scanf("%1d",&s[i]);
	if(1<=id&&id<=3) Subtask1::solve();
	else if(4<=id&&id<=6) Subtask2::solve();
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;
	scanf("%d%d",&id,&t);
	while(t--) solve();
}
