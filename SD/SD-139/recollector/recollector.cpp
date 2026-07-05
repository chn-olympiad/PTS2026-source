#include<bits/stdc++.h>
using namespace std;
vector <long long> a[10020];
long long mod=998244353;
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	long long T;
	cin>>T>>T;
	while (T--)
	{
		long long i,j;
		long long n;
		cin>>n;
		bool flag=true;
		for (i=1;i<n;i++)
		{
			long long w1,w2;
			cin>>w1>>w2;
			a[w1].push_back(w2);
			a[w2].push_back(w1);
			if (w1!=i||w2!=i+1) flag=false;
		}
		if (flag)
		{
			cout<<0<<endl;
			for (i=1;i<=n;i++) a[i].clear();
			continue;
		}
	}
	return 0;
}
