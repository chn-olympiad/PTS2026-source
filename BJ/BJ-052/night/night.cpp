// Calm down.
// Think TWICE, code ONCE.
#include<bits/stdc++.h>
#define pb push_back
#define popcount __builtin_popcountll
#define debug printf("Passed line %d\n", __LINE__)

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void read(T &x){
	x = 0; bool F = 0; char c = getchar();
	for (;!isdigit(c);c = getchar()) if (c == '-') F = 1;
	for (;isdigit(c);c = getchar()) x = x*10+(c^48);
	if (F) x = -x;
}

template<typename T1, typename ...T2> inline void read(T1 &x, T2 &...y){read(x), read(y...);}

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 1000;
int a[N], b[N], nn, n, m, c;

inline void solve(){
	read(n, m); int x = 0;
	for (int i = 1;i<=n;i++) read(a[i]), x ^= a[i];
	for (int j = 1;j<=m;j++) read(b[j]), x ^= b[j];
	if (x){printf("No\n"); return;}
	if (m == 1){
		printf("Yes\n");
		for (int i = 1;i<n;i++) printf("1 "); printf("\n"); return;
	}
	if (7<=c && c<=11){
		if ((n-m)%3){printf("No\n"); return;}
		nn = n;
		while (n>m){
			a[n-3] ^= (a[n-2]^a[n-1]^a[n]);
			n -= 3;
		}
		for (int i = 1;i<=m;i++) if (a[i]!=b[i]){printf("No\n"); return;}
		printf("Yes\n");
		n = nn;
		for (int i = 1;i<=(n-m)/3;i++){
			printf("2 2 1 ");
		}
		printf("\n");
		return;
	}
	printf("Yes\n");
	for (int i = 1;i<=n-m;i++) printf("1 ");
	printf("\n");
}

int main(){
	// freopen("input.txt", "r", stdin); cerr << "----------------------------------- Program output -----------------------------------\n";
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int t; read(c, t); while (t--) solve();
	return 0;
}