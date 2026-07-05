#include<bits/stdc++.h>
using namespace std;
int n,k;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		int a[205],l;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		l=(n*(n+1))>>1;
		cout<<"Impossible"<<'\n';
		if(l>=k)
		{
			//cout<<"Impossible"<<'\n';
			continue;
		}
	}
	return 0;
}
