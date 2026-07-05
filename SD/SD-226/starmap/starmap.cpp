#include<bits/stdc++.h>
#include "starmap.h" 
//#define int long long
#define PII pair< int, int >

using namespace std;

const int N = 1e5 + 5, mod = 998244353;
int C, T;

void init(int c, int t){
	C = c;
	T = t;
}
void starmap(int n, int m, int k, int p, vector< int > u, vector< int > v){
	int daan = n * (n - 1) / 2;
	if ((daan & 1) != (m & 1)) daan--;
	while (1){
		int rnd = rand() % 3;
		if (!rnd){
			report(daan);
			return ;
		}
		daan -= 2;
	}
}

