#include<cstdio>
#include<deque>
using namespace std;
constexpr int N=250;
int a[N+5],b[N+5];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--)
	{
		int n,m,xa=0,xb=0;
		scanf("%d%d",&n,&m);
		for(int i=0;i<n;i++)
		{
			scanf("%d",a+i);
			xa^=a[i];
		}
		for(int i=0;i<m;i++)
		{
			scanf("%d",b+i);
			xb^=b[i];
		}
		if(xa!=xb)
		{
			printf("No\n");
			continue;
		}
		if(m==1)
		{
			printf("Yes\n");
			for(int i=1;i<n;i++)
				printf("1 ");
			printf("\n");
		}
		else if(n==m)
		{
			for(int i=0;i<n;i++)
			{
				if(a[i]!=b[i])
				{
					printf("No\n");
					goto nxt;
				}
			}
			printf("Yes\n");
			printf("\n");
		}
		else if(n-m<=18)
		{
			int w=1<<(n-m);
			for(int i=0;i<w;i++)
			{
				deque<int>q;
				for(int j=0;j<n;j++)
					q.push_back(a[j]);
				for(int j=0;j<n-m;j++)
				{
					if((i>>j)&1)
					{
						int t=q.back();
						q.pop_back();
						t^=q.back();
						q.pop_back();
						q.push_front(t);
					}
					else
					{
						int t=q.front();
						q.pop_front();
						t^=q.front();
						q.pop_front();
						q.push_back(t);
					}
				}
				bool f=1;
				for(int j=0;j<m;j++)
				{
					if(q[j]!=b[j])
					{
						f=0;
						break;
					}
				}
				if(f)
				{
					printf("Yes\n");
					for(int j=0;j<n-m;j++)
						printf("%d ",((i>>j)&1)+1);
					printf("\n");
					goto nxt;
				}
			}
			printf("No\n");
		}
		else
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
				printf("1 ");
			printf("\n");
		}
		nxt:;
	}
	return 0;
}
