#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define int long long
int C;
void init(int c, int t)
{
	C = c;
}
bool z[1005][1005];
vector<pair<int, pair<int, int> > > g;
//void report(int x)
//{
//	cout << x << "!\n";
//}
//void invert(vector<int> k)
//{
//	cout << k[0] << ' ' << k[1] << ' '<< k[2] << "???\n";
//}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	if(k == 3)
	{
		g.clear();
		memset(z, 0, sizeof(z));
		int ans = n*(n-1)/2;
		for(int i = 0; i < m; i++)
		{
			z[u[i]][v[i]] = z[v[i]][u[i]] = 1;
		}
		
		for(int i = 1; i <= n; i++)
		{
			vector<int> x;
			for(int j = 1; j <= n; j++)
				if(!z[i][j]) x.push_back(j);
			ans -= x.size()%2;
		}
		report(ans);
		for(int T = 1; T <= 5; T++)
		{
		for(int i = 1; i <= n; i++)
		{
			vector<int> x;
			for(int j = i+1; j <= n; j++)
				if(!z[i][j]) x.push_back(j);
			for(int j = 0; j+1 < x.size(); j += 2)
			{
//				cout << i << ' ' << x[j] << ' ' << x[j+1] << "\n"; 
//				ans += 2;
//				if(z[x[j]][x[j+1]]) ans--;
//				else ans++;
				z[i][x[j]] = z[x[j]][i] = z[x[j+1]][i] = z[i][x[j+1]] = 1;
				z[x[j+1]][x[j]] ^= 1;
				z[x[j]][x[j+1]] ^= 1;
				g.push_back({i, {x[j], x[j+1]}});
			}
		}
		for(int i = n; i >= 1; i--)
		{
			vector<int> x;
			for(int j = i-1; j >= 1; j--)
			{
				if(!z[i][j]) x.push_back(j);
			}
			for(int j = 0; j+1 < x.size(); j += 2)
			{
//				cout << i << ' ' << x[j] << ' ' << x[j+1] << "\n"; 
//				ans += 2;
//				if(z[x[j]][x[j+1]]) ans--;
//				else ans++;
				z[i][x[j]] = z[x[j]][i] = z[x[j+1]][i] = z[i][x[j+1]] = 1;
				z[x[j+1]][x[j]] ^= 1;
				z[x[j]][x[j+1]] ^= 1;
				g.push_back({i, {x[j], x[j+1]}});
			}
		}
		}
//		for(int i = 1; i <= n; i++)
//			for(int j = i+1; j <= n; j++)
//			{
//				ans += z[i][j];
//				cout << i << ' ' << j << ' ' << z[i][j ] << '\n';
//			}
		if(g.size() <= n*(n-1)/2)
		for(auto i:g)
		{
			invert(vector<int>({i.first, i.second.first, i.second.second}));
		}
		
	}
}
//signed main()
//{
//	init(0, 1);
//	starmap(6, 1, 3, 20, vector<int>({1}), vector<int>({2}));
//}
