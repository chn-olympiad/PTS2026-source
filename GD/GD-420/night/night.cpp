#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll read() {
	ll ret = 0 ,f = 1; char ch = getchar();
	while (ch < '0' || ch > '9' ) f = (ch == '-' ? -f : f) ,ch = getchar();
	while (ch >= '0' && ch <= '9') ret = ret * 10 + ch - '0' ,ch = getchar();
	return ret * f;
}

const int N = 260;

int n ,m ,c ,T;

vector<int> ans1;
bool dfs(deque<int> &a ,deque<int> &b) {
	if (a.size() == b.size()) {
		bool dif = 0;
		for (int i = 0;i < (int)a.size();i++)
			if (a[i] != b[i]) {
				dif = 1;
				break;
			}
		if (dif) return 0;
		puts("Yes");
		for (auto i : ans1) printf("%d ",i);
		puts("");
		return 1;
	}
	
	deque<int> c = a;
	int l = c.size() ,num = c[l - 1] ^ c[l - 2];
	c.pop_back() ,c.pop_back();
	c.push_front(num);
	ans1.push_back(2);
	bool res = dfs(c ,b);
	ans1.pop_back();
	if (res) return 1;
	
	c = a;
	num = c[0] ^ c[1];
	c.pop_front() ,c.pop_front();
	c.push_back(num);
	ans1.push_back(1);
	res = dfs(c ,b);
	ans1.pop_back();
	return res;
}

void solve1() {
	n = read() ,m = read();
	
	deque<int> a(n) ,b(m);
	for (int i = 0;i < n;i++) a[i] = read();
	for (int i = 0;i < m;i++) b[i] = read();
	
	ans1.clear();
	if (!dfs(a ,b)) puts("No");
}

void solve2() {
	n = read() ,m = read();
	
	for (int i = 1;i <= n + m;i++) read();
	
	puts("Yes");
	for (int i = 1;i < n;i++) printf("1 ");
	puts(""); 
}

void A() { printf("1 1 2 "); }
void B() { printf("2 2 1 "); }
void solve3() {
	n = read() ,m = read();
	
	vector<int> a(n + 10) ,b(m + 10) ,sum(n + 10);
	for (int i = 1;i <= n;i++) a[i] = read();
	for (int i = 1;i <= m;i++) b[i] = read();
	for (int i = 1;i <= n + 1;i++) sum[i] = sum[i - 1] ^ a[i];
	
	for (int l = 0;l <= n;l++)
		for (int r = n + 1;r > l;r--) {
			int L = l ,R = n - r + 1;
//			printf("%d %d %d %d\n",l ,r ,L ,R);
			if (abs((L - 1) % 3 - (R - 1) % 3) != 1) continue;
//			printf("%d %d\n",l ,r);
			if ((n - L - R) % 3 == 0) continue;
//			printf("%d %d\n",l ,r);
			if ((n - L - R) % 3 == 1) {
				if (((L - 1) % 3) > ((R - 1) % 3)) {
					if ((sum[r - 1] ^ sum[l]) != b[2] || (sum[n] ^ sum[r - 1] ^ sum[l]) != b[1]) continue;
					puts("Yes");
					while (abs((L - 1) % 3 - (R - 1) % 3) != 1) {
						if (L > R) A() ,L -= 3;
						else B() ,R -= 3;
					}
					for (int i = 1;i <= L - 1;i++) printf("1 2 ");
					for (int i = 1;i <= (n - L - R) / 3;i++) B();
					puts("");
					return ;
				} else {
					if ((sum[r - 1] ^ sum[l]) != b[1] || (sum[n] ^ sum[r - 1] ^ sum[l]) != b[2]) continue;
					puts("Yes");
					while (abs(L % 3 - R % 3) != 1) {
						if (L > R) A() ,L -= 3;
						else B() ,R -= 3;
					}
					for (int i = 1;i <= R - 1;i++) printf("2 1 ");
					for (int i = 1;i <= (n - L - R) / 3;i++) A();
					puts("");
					return ;
				}
			} else {
				if (((L - 1) % 3) > ((R - 1) % 3)) {
//					printf("%d %d\n",l ,r);
					if ((sum[r - 1] ^ sum[l]) != b[1] || (sum[n] ^ sum[r - 1] ^ sum[l]) != b[2]) continue;
					puts("Yes");
					while (abs((L - 1) % 3 - (R - 1) % 3) != 1) {
						if (L > R) A() ,L -= 3;
						else B() ,R -= 3;
					}
					for (int i = 1;i <= L - 1;i++) printf("1 2 ");
					for (int i = 1;i <= (n - L - R) / 3;i++) B();
					printf("2 ");
					puts("");
					return ;
				} else {
					if ((sum[r - 1] ^ sum[l]) != b[2] || (sum[n] ^ sum[r - 1] ^ sum[l]) != b[1]) continue;
					puts("Yes");
					while (abs((L - 1) % 3 - (R - 1) % 3) != 1) {
						if (L > R) A() ,L -= 3;
						else B() ,R -= 3;
					}
					for (int i = 1;i <= R - 1;i++) printf("2 1 ");
					for (int i = 1;i <= (n - L - R) / 3;i++) A();
					printf("1 ");
					puts("");
					return ;
				}
			}
		}
	puts("No");
}

int main() {
	freopen("night.in" ,"r" ,stdin);
	freopen("night.out" ,"w" ,stdout);
	c = read() ,T = read();
	
	while (T--) {
//		solve3();
		if (c <= 2) solve1();
		else if (c <= 3) solve2();
		else if (c <= 6) solve3();
		else solve1();
	}
	
	return 0;
}
// 这题还是太复杂了，只会 24pts
// m=1 直接 n-1 个 1 
// m=2 复杂很多，但也还好，只有两种移法：同侧-3 和 异侧模3差1直接剩一个。 然后超级分讨即可  
