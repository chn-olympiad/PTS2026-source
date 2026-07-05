#include<bits/stdc++.h>
using namespace std;
int u[100010],v[100010];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	scanf("%d",&c);
	int n,m,rt,s,t,ox,oy,r;
	scanf("%d",&n);
	for(int i=1;i<n;i++)
		scanf("%d%d",u+i,v+i);
	if(u[1]==u[2]||u[1]==v[2])rt=u[1];
	if(v[1]==u[2]||v[1]==v[2])rt=v[1];
	scanf("%d",&m);
		while(m--)
		{
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			int ch,x,y,j;
			if(s==t)ch=1;
			else if(s==rt||t==rt)ch=2;
			else ch=3;
			if(ox)x=ch;else x=1;
			if(oy)y=ch;else y=1;
			if(ox&&oy)j=ch;
			else if(ox||oy||s==t)j=1;
			else j=0;
			if(r==1)
			{
				printf("%d\n",j);
			}
			if(r==2)
			{
				int xl=0;
				if(ch==2)xl=1+(ox&&oy);
				if(ch==3)
				{
					if(ox^oy)xl=1;
					if(ox&&oy)xl=4;
				}
				printf("%d\n",j+xl);
			}
			if(r>=3)
			{
				printf("%d\n",x*y);
			}
		}
	return 0;
}
