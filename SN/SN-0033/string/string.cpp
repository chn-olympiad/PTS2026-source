// SN-0033 Zhang Jianing XiAnJiaoTongDaXueFuShuZhongXue
#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;
char A[208];
char B[208];
int f[2011][2011];
int Opt[2011][2011];
int V[2011];
int C[2011];
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	cin >> c >> T;
	while (T--)
	{
		int n, k;
		cin >> n >> k;
		for (int i = 1; i <= n; i++) cin >> A[i];
		if (c <= 3)
		{
			bool d = false;
			int l;
			for (l = n; !d && l <= 15; l++)
			{
				for (int s = 0; s < 1 << l; s++)
				{
					for (int b = 0; b < l; b++) B[b + 1] = (s >> b & 1) + '0';
					bool f = false;
					for (int i = 1; !f && i <= l - n + 1; i++)
					{
						f = true;
						for (int j = 1; f && j <= n; j++)
							if (A[j] != B[i - 1 + j]) f = false;
					}
					if (!f) continue;
					int cnt = 0;
					for (int i = 1; i <= l; i++)
					{
						for (int j = i, x = 1; x <= n; j++, x++)
						{
							if (B[j] > A[x]) break;
							else if (B[j] < A[x])
							{
								cnt += l - j + 1;
								break;
							}
							else if (x != n) cnt++;
						}
					}
					if (cnt == k)
					{
						d = true;
						break;
					}
				}
			}
			if (d)
			{
				for (int i = 1; i <= l - 1; i++) cout << B[i];
				cout << endl;
			}
			else cout << "Impossible\n";
		}
		else if (c <= 6)
		{
			if (n == 1) cout << "Impossible\n";
			else
			{
				memset(f, 0x3f, sizeof f);
				int tot = 0;
				for (int i = 1, v = 1; v <= k; v += min(++i, n - 1))
				{
					V[i] = v;
					C[i] = i + 1;
					tot++;
					if (i >= n) f[0][v] = i;
				}
				for (int i = 1; i <= tot; i++)
				{
					for (int j = V[i]; j <= k; j++)
					{
						// f[i][j] <- f[i - 1][j], f[i][j - V[i]] + C[i]
						if (f[i - 1][j] > f[i][j - V[i]] + C[i])
						{
							f[i][j] = f[i][j - V[i]] + C[i];
							Opt[i][j] = 1;
						}
						else
						{
							f[i][j] = f[i - 1][j];
							Opt[i][j] = 0;
						}
					}
				}
				if (f[tot][k] >= 0x3f3f3f3f) cout << "Impossible\n";
				else
				{
					int x = tot, y = k;
					while (x > 0)
					{
						if (Opt[x][y] == 1)
						{
							for (int i = 1; i <= x; i++) cout << '0';
							cout << '1';
							y = y - V[x];
						}
						else if (Opt[x][y] == 0) x--;
						else break;
					}
					for (int i = 1; i <= f[x][y]; i++) cout << '0';
					cout << endl;
				}
			}
		}
	}
	return 0;
}
