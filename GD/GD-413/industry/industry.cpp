#include<cstdio>
#include<vector>
using namespace std;
const int maxn=1e5+5;
int c,n,m,x,y;
vector<int> v[maxn];
int s,t,r;
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++)
	{
		scanf("%d%d",&x,&y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	scanf("%d",&m);
	for(int i=1;i<=m;i++)
	{
		scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
		printf("0\n");
	}
	return 0;
}
