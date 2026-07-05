#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=1010;
int n,m,T,C,a[N],b[N],c[N];
void solve()
{
	cin>>n>>m;
	for(int i=n+1;i<=2*n;i++) scanf("%d",&a[i]);
	for(int i=1;i<=m;i++) scanf("%d",&b[i]);
	if(C>=3&&m==1)
	{
		for(int i=n+2;i<=2*n;i++) a[n+1]^=a[i];
		if(a[n+1]==b[1])
		{
			printf("Yes\n");
			for(int i=0;i<n-m;i++) printf("1 ");
			printf("\n");
		}
		else printf("No\n");
		return;
	}
	for(int state=0;state<(1<<(n-m));state++)
	{
		memcpy(c,a,sizeof(a));
		int l=n+1,r=2*n;
		for(int i=0;i<n-m;i++)
		{
			if(state&(1<<i)) c[++r]=c[l++]^c[l++];
			else c[--l]=c[r--]^c[r--];
		} 
		bool flag=true;
		for(int i=1,j=l;i<=m;i++,j++)
		{
			if(b[i]!=c[j]) 
			{
				flag=false;
				break;
			}
		}
		if(flag)
		{
			printf("Yes\n");
			for(int i=0;i<n-m;i++)
			{
				if(state&(1<<i)) printf("1 ");
				else printf("2 ");
			}
			printf("\n");
			return;
		}
	}
	printf("No\n");
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--)
	{
		solve();
	}
	return 0;
}
