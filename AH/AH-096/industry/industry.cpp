#include <bits/stdc++.h>
using namespace std;
const int N=110000;
int c,n,m;
int s,t,x,y,z;
struct fx{
	int a,b;
}f[N];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >>c;cin >>n;
	for (int i=1;i<n;i++)
		cin >>f[i].a>>f[i].b;
	cin >>m;
	while(m--){
		cin >>s>>t>>x>>y>>z;
		if (s+t>z&&s+z>t&&t+z>s)	cout <<"1"<<endl;
		else		cout <<"0"<<endl;
	}
	return 0;
}
