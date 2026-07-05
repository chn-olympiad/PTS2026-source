#include<iostream>
#include<vector>
#include<bits/stdc++.h>

using namespace std;

int main() {
	vector<int>v;
	cout << "13 1\n1001\n";
	for(int i = 0; i <= 1e3; i++)v.push_back(i);
	mt19937 rnd(random_device{}());
	shuffle(v.begin(), v.end(), rnd);
	for(auto s : v)cout << s << ' ';
	return 0;
}