#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <stdlib.h>
#include <vector>
#define int long long
#define N 100005
#define isdigit(ch) ('0' <= ch && ch <= '9')
using namespace std;
template<typename T>
void read(T&x) {
	x = 0;
	char ch = getchar();
	for (;!isdigit(ch);ch = getchar());
	for (;isdigit(ch);ch = getchar()) x = (x << 1) + (x << 3) + (ch ^ 48);
}
template<typename T>
void write(T x) {
	if (x > 9) write(x / 10);
	putchar(x % 10 + '0');
}
int c,n,m;
vector<int> g[N];
vector<vector<int>> a;
int sz[N],sonmax[N],sonsum[N],mxdep[N],dep[N],height[N],id[N];
void dfs(int cur,int fa) {
	dep[cur] = dep[fa] + 1;
	sz[cur] = 1;
	sonmax[cur] = sonsum[cur] = mxdep[cur] = height[cur] = 0;
	for (auto i : g[cur])
		if (i != fa) {
			dfs(i,cur);
			sz[cur] += sz[i];
			mxdep[cur] = max(mxdep[cur],mxdep[i]);
			if (sz[sonmax[cur]] < sz[i]) sonmax[cur] = i,sonsum[i] = 1;
			else if (sz[sonmax[cur]] == sz[i]) sonsum[i] ++;
		}
	height[cur] = mxdep[cur] - dep[cur] + 1;
}
int mid = 1;
int get(int x,int y) {
	if (x == mid) return 2ll;
	else return (y == mid ? 2ll : 3ll);
}
signed main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	cin >> c >> n;
	for (int i = 1;i < n;i ++) {
		int u,v;
		read(u),read(v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if (c == 1) {
		for (int i = 2;i <= n;i ++)
			if (g[i].size() == n - 1) {
				mid = i;
				break;
			}
		cin >> m;
		for (int x,y,ox,oy,r;m --;) {
			int ans = 0;
			read(x),read(y),read(ox),read(oy),read(r);
			if (x > y) swap(x,y),swap(ox,oy);
			if (y == mid) swap(x,y),swap(ox,oy);
			if (x != mid && y != mid) {
				int a[3],lena = 1;
				a[0] = x;
				if (ox == 1) {
					lena = 3;
					a[1] = mid,a[2] = y;
				}
				for (int i = 0;i < lena;i ++) {
					if (oy == 1) {
						for (int j = 0;j < lena;j ++) {
							if (get(a[i],a[j]) <= r) ans ++;
						}
					}
					else ans += (get(a[i],y) <= r);
				}
				write(ans),putchar('\n');
			}
			else {
				int a[2],len = 1;
				a[0] = x;
				if (ox == 1) {
					len ++;
					a[1] = y;
				}
				for (int i = 0;i < len;i ++) {
					if (oy == 1) {
						for (int j = 0;j < len;j ++)
							if (get(a[i],a[j]) <= r) ans ++;
					}
					else ans += (get(a[i],y) <= r);
				}
				write(ans),putchar('\n');
			}
		}
		return 0;
	}
	a.resize(n + 1);
	for (int i = 1;i <= n;i ++) a[i].resize(n + 1);
	for (int i = 1;i <= n;i ++) {
		for (int j = 1;j <= n;j ++) id[j] = j;
		dfs(i,0);
		sort(id + 1,id + 1 + n,[](int x,int y) {
			if (sonmax[x] != sonmax[y]) return sonmax[x] > sonmax[y];
			if (sonsum[x] != sonsum[y]) return sonsum[x] > sonsum[y];
			if (height[x] != height[y]) return height[x] > height[y];
			return sz[x] > sz[y];
		});
		int cnt = 1;
		for (int j = 1;j <= n;j ++,cnt ++) {
			if (j > 1 && sonmax[id[j]] == sonmax[id[j - 1]] && sonsum[id[j]] == sonsum[id[j - 1]] && height[id[j]] == height[id[j - 1]] && sz[id[j]] == sz[id[j - 1]]) cnt --;
			a[i][id[j]] = cnt;
		}
	}
//	for (int i = 1;i <= n;i ++,cout << endl)
//		for (int j = 1;j <= n;j ++) cout << a[i][j] << ' ';
	cin >> m;
	for (;m --;) {
		int s,t,ox,oy,r;
		read(s),read(t),read(ox),read(oy),read(r);
//		cout << a[s][t] << '\n';
		if (a[s][t] <= r) puts("1");
		else puts("0");
	}
	return 0;
}
