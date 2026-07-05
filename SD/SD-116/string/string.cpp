#include <bits/stdc++.h>
using namespace std;
#define N 100010
#define ll long long
int c,T,n,m,k;
char tmp[N];
int a[N];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while (T--)
	{
		int cnt=0;
		scanf("%d%d",&n,&k);
		m=n;
		scanf("%s",tmp+1);
		for (int i=1;i<=n;i++) a[i]=tmp[n-i+1]-'0';
		for (int i=n;i>=1;i--)
		{
			int ct=0;
			for (int j=i;j>=1;j--)
			{
				if (a[j+n-i]>a[j]) {ct=n+1;break;}
				if (a[j]>a[j+n-i]) break;
				ct++;
			}
			ct--;
			cnt+=ct;
		}
		if (cnt>k) {printf("Impossible\n");continue;}
		while (cnt<k)
		{
			a[++m]=0;
			int ct=0;
			for (int i=m;i>=m-n+1;i--)
			{
				if (a[i+n-m]>a[i]) {ct=n+1;break;}
				if (a[i]>a[i+n-m]) break;
				ct++;
			}
			ct--;
			if (!ct) break;
			else if (cnt+ct<=k) cnt+=ct;
			else
			{
				a[m]=1;
				ct=0;
				for (int i=m;i>=m-n+1;i--)
				{
					if (a[i+n-m]>a[i]) {ct=n+1;break;}
					if (a[i]>a[i+n-m]) break;
					ct++;
				}
				ct--;
				cnt+=ct;
			}
		}
		if (cnt!=k) printf("Impossible\n");
		else
		{
			for (int i=m;i>=1;i--) cout << a[i];
			printf("\n");
		}
	}
	return 0;
}

