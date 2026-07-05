#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;

const int N = 505;

int is[N * N];
vector<int> op[N * N];
int d[N];

void init(int c, int t)
{
	return;
}

int make(int u, int v, int n)
{
	return u * n + v;
}

void starmap(int n, int m, int k, int p, vector<int> U, vector<int> V)
{
	if(k == 2){report(n * (n - 1) / 2);return;}
//	cout << "There" << endl;
	if(k == 3)
	{
		memset(d, 0, sizeof d);
		memset(is, 0, sizeof is); 
		
		int ans = m;
		int cnt = 0;
		
		for(int i(0); i < m; ++i)
			d[U[i]]++, d[V[i]]++, is[make(U[i], V[i], n)] = is[make(V[i], U[i], n)] = 1;

		for(int _(1); _ <= p; ++_)
		{
//			cout << _ << endl; 
			int u = -1;
			for(int i(1); i <= n; ++i)
				if(d[i] <= n - 3){u = i;break;}
				
			if(u == -1)
			{
				report(ans);
				
				for(int i(1); i <= cnt; ++i)
					invert(op[i]);
				
				return;
			}
			
			int v1 = -1, v2 = -1;
			
			for(int i(1); i <= n; ++i)
			{
				if(i == u)continue;
				if(is[make(u, i, n)] == 0){v1 = i;break;}
			}
			
			if(v1 == -1)
			{
				report(ans);
				
				for(int i(1); i <= cnt; ++i)
					invert(op[i]);
				
				return;
			}
			
			for(int i(v1 + 1); i <= n; ++i)
			{
				if(i == u)continue;
				if(is[make(u, i, n)] == 0){v2 = i;break;}
			}
			
			if(v2 == -1)
			{
				report(ans);
				
				for(int i(1); i <= cnt; ++i)
					invert(op[i]);
				
				return;
			}
			
			is[make(v1, u, n)] = is[make(u, v1, n)] = 1;
			is[make(v2, u, n)] = is[make(u, v2, n)] = 1;
			is[make(v1, v2, n)] = is[make(v1, v2, n)] = (is[make(v1, v2, n)] ^ 1);
		
			op[++cnt] = {u, v1, v2};
			
			ans++;
			d[u] += 2;
			
			if(is[make(v1, v2, n)] == 1)ans += 2, d[v1] += 2, d[v2] += 2;
		}
		
		return;
	}
	report(n * (n - 1) / 2);
}
