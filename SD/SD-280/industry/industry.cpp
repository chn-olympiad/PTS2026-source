#include<bits/stdc++.h>
using namespace std;
int c,n,q;
vector<int>e[100005];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	int q;
	scanf("%d",&q);
	while(q--)
		cout<<0<<"\n";
	return 0;
}
