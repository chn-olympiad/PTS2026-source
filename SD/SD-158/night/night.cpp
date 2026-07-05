#include<bits/stdc++.h>
using namespace std;
int a[260],b[260],c[260];
deque<int> dq;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int i,mask,cases,tt,n,m,x,y;
	scanf("%d%d",&cases,&tt);
	while(tt--)
	{
		scanf("%d%d",&n,&m);
		for(i=1;i<=n;++i) scanf("%d",&a[i]);
		for(i=1;i<=m;++i) scanf("%d",&b[i]);
		if(cases<=2)
		{
			for(mask=0;mask<=(1<<n-m)-1;++mask)
			{
				dq.clear();
				for(i=1;i<=n;++i) dq.push_back(a[i]);
				for(i=0;i<=n-m-1;++i)
				if(mask&(1<<i))
				{
					x=dq.back();dq.pop_back();
					y=dq.back();dq.pop_back();
					dq.push_front(x^y);
				}
				else
				{
					x=dq.front();dq.pop_front();
					y=dq.front();dq.pop_front();
					dq.push_back(x^y);
				}
				for(i=1;i<=m;++i)
				{
					c[i]=dq.front();
					dq.pop_front();
				}
				for(i=1;i<=m;++i)
				if(b[i]!=c[i]) break;
				if(i>m)
				{
					puts("Yes");
					for(i=0;i<=n-m-1;++i)
					if(mask&(1<<i)) printf("2 ");
					else printf("1 ");
					printf("\n");
					break;
				}
			}
			if(mask==(1<<n-m)) puts("No");
		}
		else if(cases<=3)
		{
			x=0;
			for(i=1;i<=n;++i) x^=a[i];
			if(x==b[1])
			{
				puts("Yes");
				for(i=1;i<=n-1;++i) printf("1 ");
				printf("\n");
			}
			else puts("No");
		}
	}
	return 0;
}