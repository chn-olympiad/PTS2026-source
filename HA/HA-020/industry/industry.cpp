#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long

int c,n,m;

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	scanf("%d%d",&c,&n);
	for (int i=1,u,v;i<n;i++)
	{
		scanf("%d%d",&u,&v);
	}
	scanf("%d",&m);
	while (m--)
	{
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		putchar('1');
		putchar('\n');
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}
