#include<bits/stdc++.h>
using namespace std;
vector<int> e[100005];
int id,rd[100005];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&id);
	int n,q;
	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int x,y;
		scanf("%d%d",&x,&y);
		e[x].push_back(y),rd[y]++;
		e[y].push_back(x),rd[x]++;
	}
	scanf("%d",&q);
	int rt=0;
	for(int i=1;i<=n;i++) rt=rd[i]>rd[rt]?i:rt;
	while(q--)
	{
		int s,t,ox,oy,r,ans=0;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		vector<int> x,y;
		if(ox)
		{
			if(s==t) x.push_back(s);
			else
			{
				x.push_back(s);
				x.push_back(t);
				if(s!=rt&&t!=rt) x.push_back(rt);
			}
		}
		else x.push_back(s);
		if(oy)
		{
			if(s==t) y.push_back(t);
			else
			{
				y.push_back(s);
				y.push_back(t);
				if(s!=rt&&t!=rt) y.push_back(rt);
			}
		}
		else y.push_back(t);
		for(int u1:x)
		{
			for(int u2:y)
			{
				int rk=0;
				if(u1==rt)
				{
					if(u2==rt) rk=1;
					else rk=2;
				}
				else
				{
					if(u1==u2) rk=1;
					else if(u2==rt) rk=2;
					else rk=3;
				}
				ans+=(rk<=r);
			}
		}
		printf("%d\n",ans);
	}
}
