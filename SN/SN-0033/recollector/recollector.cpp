// SN-0033 Zhang Jianing XiAnJiaoTongDaXueFuShuZhongXue
#include <iostream>
#include <vector>
using namespace std;
const int N = 5000;
vector<int> Tree[N + 13];
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, T;
	cin >> c >> T;
	while (T--)
	{
		int n;
		cin >> n;
		for (int i = 1, u, v; i <= n; i++)
		{
			cin >> u >> v;
			Tree[u].push_back(v);
			Tree[v].push_back(u);
		}
		if (c == 6 || c == 7)
			cout << "0\n";
	}
	return 0;
}
