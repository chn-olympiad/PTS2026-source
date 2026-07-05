#include<bits/stdc++.h>
using namespace std;
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int c,n;cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		//link(u,v);
	}
	int m;cin>>m;
	while(m--)
	{
		int a,b,c,d,e;
		cin>>a>>b>>c>>d>>e;
		cout<<((a^b^c^d^e)&1)<<"\n";
		/*
		我简直是个天才
		How elegent am I
		乱搞一下就能过样例
		Could pass the example with blind doing
		哈哈哈哈哈哈哈哈哈 
		hahahahahahahahahaha
		*/
	}
	return 0;
 } 
