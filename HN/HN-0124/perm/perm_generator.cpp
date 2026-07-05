#include<bits/stdc++.h>
using namespace std;
#define int long long
int T=10,N=2000;
int a[30005];
signed main()
	{
	srand(time(0));
	//freopen(".in","r",stdin);
	freopen("perm3.in","w",stdout);
	cout<<0<<' '<<T<<'\n';
	for(int i=1;i<=T;i++)
		{
		cout<<N<<'\n';
		for(int j=0;j<N;j++)
			{
			a[j]=j;
			}
		random_shuffle(a,a+N);
		for(int j=0;j<N;j++)cout<<a[j]<<' ';
		cout<<'\n';
		}
	return 0;
	}
