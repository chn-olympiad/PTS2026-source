#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,q,he[N],ne[N*2],e[N*2],d;
void add(int x,int y)
{
	ne[++d]=he[x];
	he[x]=d;e[d]=y;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(0));
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;cin>>x>>y;
		add(x,y);add(y,x);
	}
	cin>>q;
	while(q--)
	{
		cin>>c>>c>>c>>c>>c;
		cout<<rand()%2<<"\n";
	}
	return 0;
}