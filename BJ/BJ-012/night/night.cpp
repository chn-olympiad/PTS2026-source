#include<stdio.h>
#include<deque>
using namespace std;
const int NR=255;
int a[NR],b[NR];
namespace Sol1
{
	bool f[NR][NR][NR];
	bool lst[NR][NR][NR];
	void DP()
	{
		int n=250;
		f[2][1][1]=1;
		for(int i=3;i<=n;++i)
		{
			for(int l=1;l<=i;++l)
			{
				for(int r=1;r<=i;++r)
				{
					if(r+1==l||(l==1&&r==i)) continue;
					if(l!=2&&r!=1)
					{
						int lp,rp;
						if(l==1) lp=i-1;
						else lp=l-2;
						if(r==2) rp=i-1;
						else rp=r-2;
						if(f[i-1][lp][rp]) f[i][l][r]=1,lst[i][l][r]=0;
					}
					if(l!=i&&r!=i-1)
					{
						int lp,rp;
						if(l==i-1) lp=1;
						else lp=l+1;
						if(r==i) rp=1;
						else rp=r+1;
						if(f[i-1][lp][rp]) f[i][l][r]=1,lst[i][l][r]=1;
					}
				}
			}
		}
		/*
		for(int i=3;i<=5;++i)
			for(int l=1;l<=i;++l)
			{
				for(int r=1;r<=i;++r)
				if(f[i][l][r]) printf("%d %d %d\n",i,l,r);
			}*/
	}
	void solve(int n)
	{
		int s=0;
		for(int i=1;i<=n;++i) s^=a[i];
		if(s!=(b[1]^b[2]))
		{
			puts("No");
			return;
		}
		for(int l=1;l<=n;++l)
		{
			s=0;
			for(int r=l;(r+1)%n!=l%n;++r)
			{
				s^=a[r];
				if(s==b[1]&&f[n][l][r])
				{
					puts("Yes");
					for(int i=n;i>2;--i)
					{
						printf("%d ",lst[i][l][r]+1);
						if(lst[i][l][r])
						{
							int lp,rp;
							if(l==i-1) lp=1;
							else lp=l+1;
							if(r==i) rp=1;
							else rp=r+1;
							l=lp,r=rp;
						}
						else
						{
							int lp,rp;
							if(l==1) lp=i-1;
							else lp=l-2;
							if(r==2) rp=i-1;
							else rp=r-2;
							l=lp,r=rp;
						}
					}
					puts("");
					return;
				}
			}
		}
		puts("No");
	}
}
namespace sol2
{
	int f[NR][NR];
	void solve(int n,int m)
	{
		for(int i=3;i<=n;++i)
		{
			
		}
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int CC,T;scanf("%d%d",&CC,&T);
	if(CC<=2)
	{	
		while(T--)
		{
			int n,m;scanf("%d%d",&n,&m);
			for(int i=1;i<=n;++i) scanf("%d",a+i);
			for(int i=1;i<=m;++i) scanf("%d",b+i);
			bool ans=0;
			for(int i=0;i<(1<<n-m);++i)
			{
				deque<int> q;
				for(int j=1;j<=n;++j) q.push_back(a[j]);
				for(int j=0;j<n-m;++j)
				{
					if(i>>j&1)
					{
						int x=q.back();q.pop_back();
						int y=q.back();q.pop_back();
						q.push_front(x^y);
					}
					else
					{
						int x=q.front();q.pop_front();
						int y=q.front();q.pop_front();
						q.push_back(x^y);
					}
				}
				bool fl=1;
				for(int j=1;j<=m;++j)
				{
					int x=q.front();q.pop_front();
					if(x!=b[j]) {fl=0;break;}
				}
				if(fl)
				{
					puts("Yes");
					for(int j=0;j<n-m;++j) printf("%d ",(i>>j&1)+1);
					puts("");
					ans=1;
					break;
				}
			}
			if(!ans) {puts("No");}
		}
		return 0;
	}
	if(1)
	{
		Sol1::DP();
		while(T--)
		{
			int n,m;scanf("%d%d",&n,&m);
			for(int i=1;i<=n;++i) scanf("%d",a+i);
			for(int i=1;i<=m;++i) scanf("%d",b+i);
			if(m==1)
			{
				int s=0;
				for(int i=1;i<=n;++i)s^=a[i];
				if(s==b[1])
				{
					puts("Yes");
					for(int j=0;j<n-m;++j)  printf("1 ");
					puts("");
				}
				else puts("No");
			}
			else
			{
				Sol1::solve(n);
			}
		}
	}
	if(CC<=11)
	{
		while(T--)
		{
			int n,m;scanf("%d%d",&n,&m);
			for(int i=1;i<=n;++i) scanf("%d",a+i);
			for(int i=1;i<=m;++i) scanf("%d",b+i);
		}
	}
	return 0;
}