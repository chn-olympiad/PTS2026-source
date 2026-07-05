#include <bits/stdc++.h>
using namespace std;
int c,T,n,m,a[305],b[305];
int op[305],A[305][305],ok;
void dfs(int now) {
	if(now == n-m+1) {
		bool o = true;
		for(int i = 1; i <= m; i++) o &= (A[n-m][i]==b[i]);
		if(o) ok = true; return ;
	}
	op[now] = 1;
	for(int i = 1; i <= n-now-1; i++) A[now][i] = A[now-1][i+2];
	A[now][n-now] = A[now-1][1]^A[now-1][2];
	dfs(now+1); if(ok) return ;
	op[now] = 2;
	for(int i = 2; i <= n-now; i++) A[now][i] = A[now-1][i-1];
	A[now][1] = A[now-1][n-now]^A[now-1][n-now+1];
	dfs(now+1);
} 
void solve() {
	cin >> n >> m; int ss = 0; ok = 0;
	for(int i = 1; i <= n; i++) cin >> a[i],ss ^= a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];
	if(m == 1) {
		//cerr << "heheh" << endl;
		if(ss != b[1]) puts("No");
		else {puts("Yes"); for(int i = 1; i < n; i++) printf("1 "); puts("");}
		return ;
	}
	for(int i = 1; i <= n; i++) A[0][i] = a[i]; dfs(1);
	if(!ok) puts("No"); else {
		puts("Yes");
		for(int i = 1; i <= n-m; i++) printf("%d ",op[i]); puts("");
		return ;
	}
} 
int main() {
	freopen("night.in","r",stdin); freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(false);
	cin >> c >> T; while(T--) solve(); 
	return 0;
}
