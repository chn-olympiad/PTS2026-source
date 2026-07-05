#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=300;
int c,n,m,a[N],b[N],tmp[N];
void solve()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	for(int i=1;i<=m;i++) scanf("%d",&b[i]);
	bool f=1;
	if(n==m)
	{
		for(int i=1;i<=n;i++)
			if(a[i]!=b[i]) f=0;
		puts(f?"Yes\n":"No");
		return;
	}
	if(m==1)
	{
		int xr1=0;
		for(int i=1;i<=n;i++) xr1^=a[i];
		if(xr1==b[1])
		{
			puts("Yes");
			for(int i=1;i<n;i++) printf("1 ");
			puts("");
		}
		else puts("No");
		return;
	}
	int p=n-m;
	for(int i=0;i<(1<<p);i++)
	{
		for(int i=1;i<=n;i++)
			tmp[i]=a[i];
		int l=1,r=n;
		for(int j=0;j<p;j++)
			if(i>>j&1)
			{
				tmp[++r]=tmp[l]^tmp[l+1];
				l+=2;
			}
			else
			{
				tmp[--l]=tmp[r]^tmp[r-1];
				r-=2;
			}
		bool flag=1;
		for(int i=1;i<=m;i++)
			if(b[i]!=tmp[l+i-1]) flag=0;
		if(flag)
		{
			puts("Yes");
			for(int j=0;j<p;j++)
				if(i>>j&1) printf("1 ");
				else printf("2 ");
			puts("");
			return;
		}
	}
	puts("No");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;scanf("%d%d",&c,&T);
	while(T--) solve();
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
