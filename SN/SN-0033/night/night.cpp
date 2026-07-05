// SN-0033 Zhang Jianing XiAnJiaoTongDaXueFuShuZhongXue
#include <iostream>
using namespace std;
int n, m;
int A[258];
int B[258];
int C[760];
int Temp[258];
int Ans[258];
bool succ;
void Search(int l, int r, int t)
{
	if (succ) return;
	if (t > n - m)
	{
		bool f = true;
		for (int i = 1; f && i <= m; i++)
			if (B[i] != C[l - 1 + i])
				f = false;
		if (f)
		{
			succ = true;
			for (int i = 1; i <= t; i++) Ans[i] = Temp[i];
		}
		return;
	}
	Temp[t] = 1;
	C[r + 1] = C[l] ^ C[l + 1];
	int c1 = C[l], c2 = C[l + 1];
	C[l] = C[l + 1] = 0;
	Search(l + 2, r + 1, t + 1);
	C[l] = c1;
	C[l + 1] = c2;
	C[r + 1] = 0;
	Temp[t] = 2;
	C[l - 1] = C[r] ^ C[r - 1];
	c1 = C[r], c2 = C[r - 1];
	C[r] = C[r - 1] = 0;
	Search(l - 1, r - 2, t + 1);
	C[r] = c1;
	C[r - 1] = c2;
	C[l - 1] = 0;
	Temp[t] = 0;
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, T;
	cin >> c >> T;
	while (T--)
	{
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> A[i];
		for (int i = 1; i <= m; i++) cin >> B[i];
		if (c <= 2)
		{
			for (int i = 1; i <= 3 * n; i++) C[i] = 0;
			for (int i = 1; i <= n - m; i++) Temp[i] = 0;
			for (int i = 1; i <= n; i++) C[n + i] = A[i];
			succ = false;
			Search(n + 1, 2 * n, 1);
			if (!succ) cout << "No\n";
			else
			{
				cout << "Yes\n";
				for (int i = 1; i <= n - m; i++) cout << Ans[i] << " ";
				cout << endl;
			}
		}
		else if (c <= 3)
		{
			int sum = 0;
			for (int i = 1; i <= n; i++)
				sum ^= A[i];
			if (sum != B[1]) cout << "No\n";
			else
			{
				cout << "Yes\n";
				for (int i = 1; i <= n - m; i++) cout << "1 ";
				cout << endl;
			}
		}
		else if (c <= 6)
		{
			
		}
		else if (c <= 11)
		{
			
		}
	}
	return 0;
}
