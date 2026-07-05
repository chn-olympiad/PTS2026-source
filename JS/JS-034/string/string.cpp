#include <bits/stdc++.h>
using namespace std;
#define test(x) cerr << "Test: " << (x) << '\n';
#define eb emplace_back
const int N=5019,mod=998244353;
char s[N], t[N];
int n, k;
bool chk(int len) 
{ // test("qwq");
	int tot=0,f=0;
	for (int i=0;i<len;++i) {
		int to=0;
		for (int j=i;j<len;++j) {
			if (s[to]==t[j]) {
				if (to==n-1) {
					f=1; break;
				} ++tot; ++to; 
			} else if (s[to]<t[j]) break;
			else {
				tot+=len-j;
				break;
			}
		}
	} return tot==k && f;
}
void solve() { // test("qwq");
	for (int sz=n;sz<=15;++sz) {
		for (int i=0;i<(1<<sz);++i) {
			for (int j=0;j<sz;++j) t[j]=(i>>j&1)+'0';
			if (chk(sz)) {
				for (int j=0;j<sz;++j) putchar(t[j]);
				puts(""); return ;
			}
		}
	}
	puts("Impossible");
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t; scanf("%d%d",&c,&t);
	while (t--) {
		scanf("%d%d",&n,&k);
		scanf("%s",s);
		if (c<=6&&c>=4) {
			if (n==1) {
				puts("Impossible");
			} else {
				int tot=0;
				for (int i=n;tot<k;++i) {
					tot+=n-1;
					if (tot==k) {
						for (int j=0;j<i;++j) putchar('0');
							puts(""); goto ed;
					}
				} puts("Impossible");
				ed:;
			}
		} else {
			solve();
		}
	} 
	return 0;
}