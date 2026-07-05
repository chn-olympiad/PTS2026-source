#include <bits/stdc++.h>
using namespace std;

const int maxn = 250;

int n , m , a[maxn + 5] , b[maxn + 5];

inline void solve() {
	scanf ("%d%d" , &n , &m);
	for (int i = 1; i <= n; i++)
		scanf ("%d" , &a[i]);
	for (int i = 1; i <= m; i++)
		scanf ("%d" , &b[i]);
	int s1 = 0 , s2 = 0;
	for (int i = 1; i <= n; i++)
		s1 ^= a[i];
	for (int i = 1; i <= m; i++)
		s2 ^= b[i];
	if (s1 == s2) printf ("Yes\n");
	else printf ("No\n");
	for (int i = 1; i <= n - m; i++)
		printf ("1 ");
	printf ("\n");
}

int main() {
	freopen("night.in" , "r" , stdin);
	freopen("night.out" , "w" , stdout);
	int c , t;
	scanf ("%d%d" , &c , &t);
	while (t--) solve();
}
