#include "starmap.h"

void init(int c, int t) {
    return;
}
std::map<std::pair<int,int>, int> mp;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
	mp.clear();
    report(n * (n - 1) / 2);
    for(int i = 1; i <= m; i++)
    {
        mp[{u[i], v[i]}]++;
        mp[{v[i], u[i]}]++;
    }
    for(int i = 1; i <= n; i++)
    {
		for(int j = i + 1; j <= n; j++)
		{
			if(mp[{i, j}] == 0)
			{
				invert({i, j});
			}
		}
	}
}
