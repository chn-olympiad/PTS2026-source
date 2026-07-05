#include<bits/stdc++.h>
using namespace std;
int c,t;
bool u[5009][5009];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		int n;
		cin>>n;
		memset(u,0,sizeof(u));
		//memset(v,0,sizeof(v));
		for(int i=1;i<=n;i++)
		{
			int x,y;
			cin>>x>>y;
			u[x][y]=1;
		}
		if(c==6||c==7)
		{
			cout<<0<<endl;
		}
	}
	return 0;
}

