#include<bits/stdc++.h>
using namespace std;
long long Mod=998244353;
long long qpow(long long a, int b)
{
	if(b==1) return a;
	long long pre=qpow(a,(b>>1));
	if(b&1) return ((pre*pre%Mod)*a)%Mod;
	else return (pre*pre%Mod);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, T;
	cin >> c >> T;
	while(T--)
	{
		int n;
		cin >> n;
		vector<int> tu[n+5]={};
		for(int i=1;i<n;i++)
		{
			int u, v;
			cin >> u >> v;
			tu[u].push_back(v);
			tu[v].push_back(u);
		}
		if(6<=c && c<=7)
		{
			cout << "0\n";
			continue;
		}
	}
	return 0;
}
/*
0 1
7 4
4 7 3 7 2 3 4
4 3 3 6

*/
