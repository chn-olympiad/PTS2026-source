#include "starmap.h"
#include <iostream>
#include <cstring>

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	int a[600][600], num = m;
	memset(a, 0, sizeof(a));
	for (int i = 0; i < m; i++){
		a[u[i]][v[i]] = 1, a[v[i]][u[i]] = 1;
	}
	if (k == 3)
	{
		int d[200005][3];
		memset(d, 0, sizeof(d));
		int sum = 0;
		bool flag = 1;
		while (flag)
		{
			flag = 0;
			for (int i = 1; i <= n; i++)
				for (int j = i + 1; j <= n; j++)
					for (int l = j + 1; l <= n; l++)
					{
						if (a[i][j] && !a[i][l] && !a[j][l])
						{
							flag = 1;
							num++;
							sum++;
							d[sum][0] = i;
							d[sum][1] = j;
							d[sum][2] = l;
							a[i][j] = 0, a[j][i] = 0;
							a[i][l] = 1, a[l][i] = 1, a[l][j] = 1, a[j][l] = 1;
						}
						if (a[i][l] && !a[i][j] && !a[j][l])
						{
							flag = 1;
							num++;
							sum++;
							d[sum][0] = i;
							d[sum][1] = j;
							d[sum][2] = l;
								a[i][l] = 0, a[l][i] = 0;
							a[i][j] = 1, a[j][i] = 1, a[l][j] = 1, a[j][l] = 1;
						}
						if (a[l][j] && !a[i][l] && !a[j][i])
						{
							flag = 1;
							num++;
							sum++;
								d[sum][0] = i;
							d[sum][1] = j;
							d[sum][2] = l;
							a[l][j] = 0, a[j][l] = 0;
							a[i][l] = 1, a[l][i] = 1, a[i][j] = 1, a[j][i] = 1;
						}
						if (!a[i][j] && !a[i][l] && !a[j][l]) 
						{
							flag = 1;
							num += 3;
							sum++;
							d[sum][0] = i;
							d[sum][1] = j;
							d[sum][2] = l;
							a[i][j] = 1, a[j][l] = 1, a[i][l] = 1, a[j][i] = 1, a[l][j] = 1, a[l][i] = 1;
						}
					}
			}
		report(num);
		std::vector<int> inv;
		inv.push_back(d[1][0]);
		inv.push_back(d[1][1]);
		inv.push_back(d[1][2]);
		invert(inv);
		for (int i = 2; i <= std::min(sum, p); i++)
		{
			inv[0] = d[i][0];
			inv[1] = d[i][1];
			inv[2] = d[i][2];
			invert(inv);
		}
	}    
}
