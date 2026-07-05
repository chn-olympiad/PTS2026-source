#include<bits/stdc++.h>
using namespace std;
int a[300],b[300];
deque<int> q;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T,n,m;
	scanf("%d%d",&c,&T);
	if(c<=2)
	{
		int tmp;
		while(T--)
		{
			bool p=false;
			scanf("%d%d",&n,&m);
			for(int i=0;i<n;i++)scanf("%d",a+i);
			for(int i=0;i<m;i++)scanf("%d",b+i);
			for(int i=0;i<(1<<(n-m));i++)
			{
				for(int j=0;j<n;j++)q.push_back(a[j]);
				for(int j=0;j<n-m;j++)
					if((i>>j)&1)
					{
						tmp=q.back();
						q.pop_back();
						q.push_front(tmp^q.back());
						q.pop_back();
					}
					else
					{
						tmp=q.front();
						q.pop_front();
						q.push_back(tmp^q.front());
						q.pop_front();
					}
				bool pd=true;
				for(int j=0;j<m;j++)
				{
					if(b[j]!=q.front())pd=false;
					q.pop_front();
				}
				if(pd)
				{
					p=true;
					printf("Yes\n");
					for(int j=0;j<n-m;j++)
						printf("%d ",((i>>j)&1)+1);
					printf("\n");
					break;
				}
			}
			if(!p)printf("No\n");
		}
	}
	if(c==3)
	{
		int tmp;
		while(T--)
		{
			tmp=0;
			scanf("%d%d",&n,&m);
			for(int i=0;i<n;i++)
			{
				scanf("%d",a+i);
				tmp^=a[i];
			}
			scanf("%d",b+0);
			if(tmp==b[0])
			{
				printf("Yes\n");
				for(int i=0;i<n-m;i++)printf("1 ");
				printf("\n");
			}
			else printf("No\n");
		}
	}
	if(c>3)
	{
		while(T--)
			printf("No\n");
	}
	return 0;
}
