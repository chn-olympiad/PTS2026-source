#include<bits/stdc++.h>
#include "perm.h" 
//#define int long long
#define PII pair< int, int >

using namespace std;

const int N = 1e5 + 5, mod = 998244353;
int C, T, i, dan, mn;
bool a[N];
vector< int > daan;

void init(int c, int t){
	C = c;
	T = t;
}
vector< int > perm(int n){
	daan.clear();
	for (int i = 1; i <= n; i++) daan.push_back(0);
	memset(a, false, sizeof a);
	mn = n;
	dan = n - 1;
	for (i = 1; i < n; i++){
		int aaa = query(i, n - 1);
		if (aaa < mn){
			daan[i-1] = aaa;
			mn = aaa;
			a[aaa] = true;
		}
		else {
			while (a[dan]) dan--;
			daan[i-1] = dan;
			a[dan] = true;
		}
		if (!mn) break;
	}
	mn = n;
	for (int j = n - 1; j >= i; j--){
		int aaa = query(0, i - 1);
		if (aaa < mn){
			daan[i-1] = aaa;
			mn = aaa;
			a[aaa] = true;
		}
		else {
			while (a[dan]) dan--;
			daan[i-1] = dan;
			a[dan] = true;
		}
	}
	return daan;
}

