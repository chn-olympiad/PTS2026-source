#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

void init(int c, int t) {
	return;
} 

int ans;
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v) {
	if (k == 2 && p + m >= (n * (n - 1)) / 2) ans = n * (n - 1) / 2;
	else if (k == 2) ans = p + m; 
	report(ans);
}
