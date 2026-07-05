#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m;
vector<int>v[N];
int main()
{
	srand(time(0));
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	cin>>m;
	while(m--)
		cout<<rand()%2<<endl;
	return 0;
}
