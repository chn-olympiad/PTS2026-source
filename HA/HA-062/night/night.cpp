#include<bits/stdc++.h>
#define pb push_back
using namespace std;
inline int re()
{
	char c=getchar();
	int x=0,f=1;
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
int C,T;
const int N=310;
int a[N],b[N];
int n,m;
deque<int> q;
vector<int> vec(N),tmp;
bool succ;
void dfs(int c)
{
	if(succ==1) return;
	if(c>n-m)
	{
		bool flag=1;
		tmp.clear();tmp.pb(-100);
		while(!q.empty())
		{
			tmp.pb(q.front());
			q.pop_front();
		}
		for(int i=1;i<=m;i++)
		{
			if(tmp[i]!=b[i])
			{
				flag=0;
				break;
			}
		}
		if(flag==0)
		{
			for(int i=1;i<=m;i++) q.pb(tmp[i]);
			return;
		}
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("%d ",vec[i]);
		printf("\n");
		succ=1;
		return;
	}
	int tmpa=q.front();q.pop_front();
	int tmpb=q.front();q.pop_front();
	q.push_back(tmpa^tmpb);
	vec[c]=1;
	dfs(c+1);
	if(succ==1) return;
	q.pop_back();q.push_front(tmpb);q.push_front(tmpa);
	
	tmpa=q.back();q.pop_back();
	tmpb=q.back();q.pop_back();
	q.push_front(tmpa^tmpb);
	vec[c]=2;
	dfs(c+1);
	if(succ==1) return;
	q.pop_front();
	q.push_back(tmpb);q.push_back(tmpa);
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=re();T=re();
	while(T--)
	{
		n=re();m=re();
		for(int i=1;i<=n;i++) a[i]=re();
		for(int i=1;i<=m;i++) b[i]=re();
		if(C<=2)
		{
			for(int i=1;i<=n;i++) q.push_back(a[i]);
			dfs(1);
			if(succ==0) printf("No\n");
			q.clear();vec.clear();tmp.clear();succ=0;
		}
		else
		{
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1])
			{
				printf("Yes\n");
				for(int i=1;i<n;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
		}
	}
	return 0;
}
