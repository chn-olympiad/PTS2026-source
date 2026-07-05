#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_map>
using namespace std;

constexpr int MAXN = 205, MAXK = 3005, MAXM = 305;
int n, k;
string s;
unordered_map<string, string> ans[MAXK];

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	
	int C, T; cin >> C >> T;
	
	if (C <= 3)
	{
		for (int len = 15; len >= 1; len--)
		{
			for (int z = 0; z < (1 << len); z++)
			{
				string tmp = "";
				for (int j = 1; j <= len; j++)
					tmp += '0' + ((z >> (len - j)) & 1);
	//			cerr << tmp << '\n';
				
				vector<string> vec;
				for (int l = 0; l < len; l++)
					for (int r = l + 1; r <= len; r++)
					{
						vec.push_back(tmp.substr(l, r - l));
	//					cerr << "  " << l << ',' << r << ' ' << tmp.substr(l, r) << '\n';
					}
				
				sort(vec.begin(), vec.end());
	//			vec.erase(unique(vec.begin(), vec.end()), vec.end());
				for (int i = 1; i < min(201, (int)vec.size()); i++)
				{
					if (vec[i] == vec[i - 1]) continue;
	//				printf("%s -> %s(%dth)\n", tmp.c_str(), vec[i].c_str(), i);
					ans[i][vec[i]] = tmp;
				}
			}
		}
	//	int tot = 0;
	//	for (int i = 0; i <= 201; i++)
	//		tot += ans[i].size();
	//	cerr << tot << '\n';
	}
	
	while (T--)
	{
		cin >> n >> k >> s;
		if (C <= 3)
		{
			string ult = ans[k][s];
			cout << (ult == "" ? "Impossible" : ult) << '\n';
		}
		else cout << "Impossible" << '\n';
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/