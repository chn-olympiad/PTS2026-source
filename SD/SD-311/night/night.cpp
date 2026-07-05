#include<cstdio>
#include<iostream>
#include<algorithm>
#include<cmath>
#define int long long
using namespace std;
signed main(){
	freopen("night.in","r",stdin);
	froepen("night.out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--)
	{
		int n,m;
		cin >> n >> m;
		int sumx1=0,sumx2=0,a;
		for(int i=1;i<=n;i++)
		{
			cin >> a;
			sumx1^=a;
		}
		for(int i=1;i<=m;i++)
		{
			cin >> a;
			sumx2^=a;
		}
		if(sumx1==sumx2)
		{
			cout << "Yes" << endl;
			for(int i=1;i<=abs(n-m)+1;i++)
			{
				cout << 1 << " ";
			}
			cout << endl;
		}
		else
		{
			cout << "No" << endl;
		}
	}
	return 0;
}
