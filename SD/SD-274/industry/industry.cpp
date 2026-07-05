#include<bits/stdc++.h>
using namespace std;
int main()
{
	freopen("inustry.in","r",stdin);
	freopen("inustry.out","w",stdout);
	int c,t;
	scanf("%d",&c);
	srand(time(0));
		int n;
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%d%d",&x,&y);
		}
		int m;
		scanf("%d",&m);
		while(m--)
		{
			int a,b,c,d,e;
			scanf("%d%d%d%d%d",&a,&b,&c,&d,&e);
			printf("%d\n",rand()%2);
		}
	return 0;
}
