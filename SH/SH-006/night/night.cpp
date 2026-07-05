#include<bits/stdc++.h>
using namespace std;
namespace IO
{
	char buf[1<<15],*p1,*p2,ibuf;
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,sizeof(buf),stdin)),p1==p2?EOF:*p1++)
	int rd(int x=0,int f=1)
	{
		for(;!isdigit(ibuf);ibuf=getchar())if(ibuf=='-')f=-1;
		for(;isdigit(ibuf);ibuf=getchar())x=x*10+(ibuf^48);
			return x*f;
	}
	int rds(char*s,int n=0)
	{
		for(;!isgraph(ibuf);ibuf=getchar());
		for(;isgraph(ibuf);ibuf=getchar())s[n++]=ibuf;
			return s[n]=0,n;
	}
}
using IO::rd;using IO::rds;
int a[1010],b[1010];
int n,m;
namespace nnnn1
{
	int ans[1000];
	bool dfs(int l,int r,int x=0)
	{
		// cerr<<"DFS: "<<l<<' '<<r<<endl;
		// for(int i=l;i<r;i++)cerr<<a[i]<<' ';cerr<<endl;
		if(r-l==m)
		{
			for(int i=l;i<r;i++)if(a[i]!=b[i-l+1])return 0;
			return 1;
		}
		ans[x]=2;
		int tmp=a[l-1];
		a[l-1]=a[r-1]^a[r-2];
		if(dfs(l-1,r-2,x+1))return 1;
		a[l-1]=tmp;
		ans[x]=1;
		tmp=a[r];
		a[r]=a[l]^a[l+1];
		if(dfs(l+2,r+1,x+1))return 1;
		a[r]=tmp;
		return 0;
	}
	void solve1()
	{
		for(int i=1;i<=n;i++)a[i+500]=a[i];
		bool res=dfs(501,n+501);
		if(res)
		{
			puts("Yes");
			for(int i=0;i<n-m;i++)printf("%d ",ans[i]);
				puts("");
		}
		else puts("No");
	}
}
namespace nnnn2
{
	void solve2()
	{
		int Q=0;for(int i=1;i<=n;i++)Q^=a[i];
		if(Q==b[1])
		{
			puts("Yes");
			for(int i=0;i<n-m;i++)printf("%d ",1);
				puts("");
		}
		else puts("No");
	}
}
namespace nnnn3
{
	bool f[303][303];//b,a
	int pre[303][303];
	void solve3()
	{
		f[3][4]=1;
		for(int i=1;i<=n;i++)a[i]^=a[i-1];
		for(int i=4;i<=m;i++)
		{
			f[i][i+1]=1;
			for(int j=i;j<=n;j++)if(f[i-1][j])
			{
				for(int l=4;l<=n-j+1;l+=3)
				{
					cerr<<i<<' '<<j<<' '<<l<<endl;
					if(a[j+l-1]^a[j-1]^b[i])continue;
					if(f[i][j+l])continue;
					cerr<<i<<' '<<j<<' '<<l<<endl;
					pre[i][j+l]=j;f[i][j+l]=1;
				}
			}
		}
		if(!f[m][n+1])
		{
			puts("No");
			return;
		}
		puts("Yes");
		int cnt=0;n++;
		while(n!=m+1)
		{
			int x=n-pre[m][n];
			// cerr<<"QWEE"<<n<<' '<<m<<' '<<x<<endl;
			x/=3;cnt++;x--;
			for(int i=0;i<x;i++)printf("1 1 2 ");
				printf("1 1 ");
			n=pre[m][n];m--;
		}
		for(int i=0;i<cnt;i++)printf("2 ");
			puts("");
	}
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=rd(),T=rd();
	while(T--)
	{
		n=rd(),m=rd();
		for(int i=1;i<=n;i++)a[i]=rd();
		for(int i=1;i<=m;i++)b[i]=rd();
		if(c==1||c==2)nnnn1::solve1();
		else if(c==3)nnnn2::solve2();
		else if(7<=c&&c<=11)nnnn3::solve3();
	}
}
