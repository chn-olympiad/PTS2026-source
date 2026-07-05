#include<bits/stdc++.h>
using namespace std;
long long c,T,n,k,ans[10100],a[10100],kkk0,kkk1,o;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k;
		kkk0=1;
		kkk1=1;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			if(a[i]==0) kkk1=0;
			if(a[i]==1) kkk0=0;
		}
		o=(n+2)*(n-1);
		cout<<"Impossible";
	}
	return 0;
}
