#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=510;
int c,t,n,m;
ll a[N],b[N];
int p[N],flag=0,ans[N];
list<int> h;
void dfs(int x)
{
	if(flag) return;
	if(x>n-m)
	{
		h.clear();
		for(int i=1;i<=n;i++) h.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
		{
			if(p[i]==1)
			{
				int x=h.front();h.pop_front();int y=h.front();h.pop_front();
				h.push_back(x^y);
			}
			else
			{
				int x=h.back();h.pop_back();int y=h.back();h.pop_back();
				h.push_front(x^y);
			}
		}
		for(int i=1;i<=m;i++)
		{
			if(h.front()!=b[i]) return;
			h.pop_front();
		}
		flag=1;for(int i=1;i<=n-m;i++) ans[i]=p[i];
		return;
	}
	p[x]=1;
	dfs(x+1);
	p[x]=2;
	dfs(x+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(int j=1;j<=m;j++) scanf("%lld",&b[j]);
		ll sum1=0,sum2=0;
		for(int i=1;i<=n;i++) sum1^=a[i];
		for(int i=1;i<=m;i++) sum2^=b[i];
		if(sum1!=sum2)
		{
			printf("No\n");
		}
		else if(m==1||n-m>=16)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1 ");printf("\n");
		}
		else
		{
			flag=0;
			dfs(1);
			if(!flag) printf("No\n");
			else
			{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("%d ",ans[i]);printf("\n");
			}
		}
	}
	return 0;
}