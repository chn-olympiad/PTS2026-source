#include <iostream>
#include <cstdio>
#include <cstring>
#include <stdlib.h>
#include <algorithm>
#include <vector>
//#include <queue>
#define int long long
#define N 205
#define M 3005
using namespace std;
int c,T,n,k,a[N],b[N];
char s[N];
int t = (1 << 15);
//priority_queue<int> q;
void solve(){
	scanf("%lld%lld",&n,&k);
	scanf("%s",s + 1);
	for (int i = 1;i <= n;i ++) a[i] = s[i] - '0';//pay attention to prioritize the special points.
	bool flag1 = 1;
	for (int i = 1;i <= n;i ++) flag1 &= (s[i] == '0');
//	if (flag1) {
//		//x(n-1)(n-2)/2+y(n-1)+t(t+1)/2=k,make y+(n-2)x+x-1+[t!=0]+t=y+(n-1)x-1+t+[t!=0](t<=n-1)
//		//1 -> split.
//		/*0000  10
//		0000  --> 000010  --> y=2,x=1,t=1,2+3*1-1+1+1=6
//		3321      332101
//		
//		k=14?
//		00000 --> 00000100
//		33321     33321
//		
//		0 2
//		4 10 0000
//		4 0 3 1
//		010000
//		4 14 0000
//		1000000000000000000 0 0 0
//		010100000
//		*/
//		int tmp = (n - 1) * (n - 2) / 2,tmp2 = n - 1,ans = 1e18,ansx = 0,ansy = 0,anst = 0;
//		for (int y = k / tmp2;y >= 0;y --) {
//			int sum = y * tmp2;
//			for (int x = (y != 0);x * tmp + sum <= k;x ++) {
//				if (x * tmp + sum == k) {
//					int temp = y + (n - 1) * x - 1;
//					if (ans > temp) ans = temp,ansx = x,ansy = y,anst = 0;
//					continue;
//				}
//				for (int t = 1;t <= n - 1;t ++) {
//					if (x * tmp + sum + t * (t + 1) / 2 == k) {
//						int temp = y + (n - 1) * x + t;
//						if (ans > temp) ans = temp,ansx = x,ansy = y,anst = t;
//					}
//				}
//			}
//		}
//		cout << ans << ' ' << ansx << ' ' << ansy << ' ' << anst << '\n';
//		
//	}
//	if (n <= 15 && k <= 200) {
		for (int m = 1;m <= 15;m ++)
			for (int i = 0;i < (1 << m);i ++) {
				bool fl = 0;
				for (int j = 0;j < m;j ++) b[j + 1] = (i >> j) & 1;
//				cout << m << ' ' << i << '\n';
//				for (int j = 1;j <= m;j ++) cout << b[j] << ' ';
//				cout << '\n';
				for (int j = 1;j <= m - n + 1;j ++) {
					bool flag = 1;
					for (int k = 0;k < n;k ++)
						if (a[k + 1] != b[j + k]) {
							flag = 0;
							break;
						}
					if (flag) {
						fl = 1;
						break;
					}
				}
				if (!fl) continue;
//				cout << "OK\n";
				int cnt = 0;
//				m = 6,b[1] = 0,b[2] = 1,b[3] = 1,b[4] = 1,b[5] = 0,b[6] = 0;
				for (int l = 1;l <= m;l ++) {
					if (a[1] < b[l]) continue;
					int r = l + 1;
					if (a[1] > b[l]) {
						cnt += m - l + 1;
						continue;
					}
					while(r <= m && r - l + 1 <= n && a[r - l + 1] == b[r]) r ++;
//					cout << l << ' ' << r << ' ' << cnt << ' ' << a[r - l + 1] << ' ' << b[r] << '\n';
					if (r - l + 1 == n + 1) cnt += n - 1;
					else if (a[r - l + 1] > b[r]) cnt += m - l + 1;
					else cnt += r - l;
				}
//				cout << cnt <<'\n';
				if (cnt == k) {
					for (int i = 1;i <= m;i ++) putchar(b[i] + '0');
					putchar('\n');
					return;
				}
			}
		puts("Impossible");
		return;
//	}
}
signed main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	cin >> c >> T;
	for (;T--;) solve();
	return 0;
}
