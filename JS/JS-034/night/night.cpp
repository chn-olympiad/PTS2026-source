#include <bits/stdc++.h>
using namespace std;
#define test(x) cerr << "Test: " << (x) << '\n';
#define eb emplace_back
const int N=5019,mod=998244353;
#define ll long long
int n, m, a[N], b[N], c[N];
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int tc,t; scanf("%d%d",&tc,&t);
	while (t--) {
		scanf("%d%d",&n,&m);
		for (int i=1;i<=n;++i) scanf("%d",&a[i]);
		for (int i=1;i<=m;++i) scanf("%d",&b[i]);
		if (m==1) {
			int res=0;
			for (int i=1;i<=n;++i) res^=a[i];
				if (res==b[1]) {
					puts("Yes");
					for (int i=1;i<=n-m;++i) printf("1 ");
						puts("");
				} else puts("No");
		} else if (n-m<=16) {
			int sz=n-m;
			for (int i=0;i<(1<<sz);++i) {
				int L=300,R=299;
				for (int j=1;j<=n;++j) c[++R]=a[j];
				for (int j=0;j<sz;++j) {
					if (i>>j&1) {
						c[--L]=c[R]^c[R-1];
						R-=2;
					} else {
						c[++R]=c[L]^c[L+1]; L+=2;
					}
				}
				bool ok=1;
				for (int j=1;j<=m;++j) if (c[L+j-1]!=b[j]) ok=0;
				if (ok) {
					puts("Yes");
					for (int j=0;j<sz;++j) printf("%d ", (i>>j&1)+1);
						puts("");
					goto ed;
				}
			}
			puts("No");
			ed:;
		} else puts("No");
	}
	return 0;
}