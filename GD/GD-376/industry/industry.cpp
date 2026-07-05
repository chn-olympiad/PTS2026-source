#include<bits/stdc++.h>
using namespace std;
#ifdef DEBUG
#define dc(x) cerr<<x
#define de(x) cerr<<#x<<'='<<(x)<<' '
#define bug(x) cerr<<#x<<'='<<(x)<<'\n';
#else
#define dc(x) (void)0
#define de(x) (void)0
#define bug(x) (void)0
#endif
#define rep(i,j,k) for(int i=(j);i<=k;i++)
#define per(i,j,k) for(int i=(j);i>=k;i--)
inline int read();
int n, t = 100;
bool st[10000];
int main() {
	srand(time(0));
	n = 7;
	cout<<0<<' '<<t<<endl;
	while (t--) {
		cout<<n<<endl;
		rep(i, 0, n) st[i] = 0;
		rep(i, 1, n) {
			int k = rand() % n;
			while (st[k]) k = rand() % n;
			cout << k << ' ';
			st[k] = true;
		}
		cout<<endl;
	}
	return 0;
}
inline int read() {
	int f = 1, w = 0, ch = getchar();
	for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = -1;
	for (; isdigit(ch); ch = getchar()) w = w * 10 + ch - '0';
	return f * w;
}
