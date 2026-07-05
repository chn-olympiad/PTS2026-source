#include<bits/stdc++.h>
typedef int int32;
#define int long long
using namespace std;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cout << "Hello world!";
	int sum = 0;
	auto f = [&]()
	{
		auto& tmp = sum;
		tmp = 1;
	};
	f();
	cout << sum << '\n';
	return 0;
}