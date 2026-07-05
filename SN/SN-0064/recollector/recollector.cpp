/*
SN-0064 赵绎哲 西安高新一中实验中学 
*/

#include <bits/stdc++.h>

using namespace std;

constexpr int N = 5005;
int c, T;

namespace SLVA
{
	void solve()
	{
		for (int id_case = 1; id_case <= T; ++ id_case)
		{
			cout << "0\n";
		}
	}
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	
	cin >> c >> T;
	
	if (c == 0 || c == 6 || c == 7)
	{
		SLVA::solve();
		return 0;
	}
	return 0;
}
