#include<bits/stdc++.h>
using namespace std;
constexpr int N=505;
int n, m;
int a[N], b[N];
map<int, int>now;
void work()
{
	cin>>n>>m;
	for(int i=1; i<=n; i++)cin>>a[i];
	for(int i=1; i<=m; i++)cin>>b[i];
	if(n-m<=16)
	{
		if(n==m)
		{
			int bj=1;
			for(int i=1; i<=n; i++)
			{
				if(a[i]!=b[i]){bj=0;break;}
			}
			if(bj)puts("Yes\n");
			else puts("No");
			return;
		}
		for(int i=0; i<1<<(n-m); i++)
		{
			now.clear();
			for(int j=1; j<=n; j++)now[j]=a[j];
			int l=1, r=n;
			for(int j=0; j<n-m; j++)
			{
				if(!(i>>j&1))
				{
					now[++r]=now[l]^now[l+1];
					l+=2;
				}
				else
				{
					now[--l]=now[r]^now[r-1];
					r-=2;
				}
			}
			int bj=1;
			for(int j=l; j<=r; j++)
			{
				if(now[j]!=b[j-l+1]){bj=0;}
			}
			if(bj)
			{
				puts("Yes");
				for(int j=0; j<n-m; j++)
				{
					printf("%d ", (i>>j&1)+1);
				}
				puts("");
				return;
			}
		}
		puts("No");
		return;
	}
	if(m==1)
	{
		int s=0;
		for(int i=1; i<=n; i++)s^=a[i];
		if(s==b[1])
		{
			puts("Yes");
			for(int i=1; i<=n-m; i++)printf("1 ");
			puts("");
		}
		else
		{
			puts("No");
		}
		return;
	}
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, T;
	cin>>c>>T;
	while(T--)work();
}