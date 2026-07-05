#include<bits/stdc++.h>
using namespace std;
void Solve()
{
	system("g++ industry.cpp -o industry -O2 -static -std=gnu++14 -Wall -Wextra -Wshadow");
	system("cp industry8.in industry.in");
	system("cp industry8.ans industry.ans");
	system("time ./industry && diff -Zq industry.out industry.ans");
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0);
	int T=1;
	while(T--) Solve();
	return 0;
}