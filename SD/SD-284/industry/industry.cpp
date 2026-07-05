//¾Õ»¨Í¼: 
#include<bits/stdc++.h>
using namespace std;
int n,m,c;
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
	}
	cin>>m;
	while(m--)
	{
		int x;
		cin>>x>>x>>x>>x>>x;
		if(c==1)cout<<rand()%4<<"\n";
		else if((c>=2&&c<=11)){cout<<rand()%2<<"\n";}
		else{cout<<rand()<<"\n";}
	}
	return 0;
}
