#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define ull unsigned ll
using namespace std;
const int N=255;
int C;
int n,m;
int a[N],b[N];
namespace S1{
	int res[N];
	int R[N];
	deque<int> q;
	bool ok=0;
	void dfs(int l)
	{
		if(ok) return;
		if(l==n-m+1)
		{
			for(int i=1;i<=m;i++)
			{
				if(q.front()^b[i]) return ;
				q.pop_front();
			}
			ok=1;
			for(int i=1;i<=n-m;i++) R[i]=res[i];
			return;
		}
		res[l]=1;
		int x=q.front();q.pop_front();
		int y=q.front();q.pop_front();
		q.push_back(x^y);
		dfs(l+1);
		q.push_front(y);
		q.push_front(x);
		q.pop_back();
		
		res[l]=2;
		x=q.back(),q.pop_back();
		y=q.back(),q.pop_back();
		q.push_front(x^y);
		dfs(l+1);
		q.push_back(y);
		q.push_back(x);
		q.pop_front();
	}
	void solve()
	{
		ok=0;
		q.clear();
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		dfs(1);
		if(!ok) printf("No\n");
		else
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("%d ",R[i]);
			printf("\n");
		}
	}
}
namespace S2{
	int sum;
	void solve()
	{
		sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum^b[1]) printf("No\n");
		else
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1 ");
			printf("\n");
		}
	}
}
namespace S3{
	int sum;
	void solve()
	{
		sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum^b[1]) printf("No\n");
		else
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1 ");
			printf("\n");
		}
	}
}
void mian()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%d",a+i);
	for(int i=1;i<=m;i++) scanf("%d",b+i);
	if(C<=2)
	{
		S1::solve();
		return;
	}
	if(m==1)
	{
		S2::solve();
		return;
	}
//	if(m==2)
//	{
//		S3::solve();
//		return;
//	}
	printf("No\n");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;
	scanf("%d%d",&C,&T);
	while(T--) mian();
	return 0;
}
