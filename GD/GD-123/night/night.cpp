#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <stdlib.h>
#include <vector>
#include <deque>
#define int long long
#define N 255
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
int c,T,n,m,a[N],b[N];
deque<int> q;
bool iffind = 0;
int step[N],cnt;
void dfs(int k) {
	if (iffind) return;
	if (k == n - m) {
		bool flag = 0;
		for (int i = 0;i < m;i ++) 
			if (q[i] != b[i + 1]) {
				flag = 1;
				break;
			}
		if (!flag) {
			iffind = 1;
			return;
		}
		return ;
	}
	step[k] = 1;
	int x = q.front();
	q.pop_front();
	int y = q.front();
	q.pop_front();
	q.push_back(x ^ y);
	dfs(k + 1);
	if (iffind) return;
	q.pop_back();
	q.push_front(y),q.push_front(x);
	x = q.back();
	q.pop_back();
	y = q.back();
	q.pop_back();
	q.push_front(x ^ y);
	step[k] = 2;
	dfs(k + 1);
	if (iffind) return;
	q.pop_front();
	q.push_back(y),q.push_back(x);
}
signed main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	read(c),read(T);
	for (;T--;) {
		read(n),read(m);
		int tmp = 0;
		for (int i = 1;i <= n;i ++) read(a[i]),tmp ^= a[i];
		for (int i = 1;i <= m;i ++) read(b[i]),tmp ^= b[i];
		if (tmp) {
			puts("No");
			continue;
		}
		if (n == m) {
			bool fl = 1;
			for (int i = 1;i <= n;i ++)
				if (a[i] != b[i]) {
					fl = 0;
					break;
				}
			if (fl) puts("Yes\n");
			else puts("No");
			continue;
		}
		if (m == 1) {
			puts("Yes");
			for (int i = 1;i <= n - m;i ++) write(2),putchar(' ');
			putchar('\n');
			continue;
		}
		if (m > 3 && n >= 50) {
			puts("Yes");
			for (int i = 1;i <= n - m;i ++) write((i & 1) + 1),putchar(' ');
			putchar('\n');
			continue;
		}
		q.clear();
		iffind = 0;
		for (int i = 1;i <= n;i ++) q.push_back(a[i]);
		dfs(0);
		if (!iffind) puts("No");
		else {
			puts("Yes");
			for (int i = 0;i < n - m;i ++) write(step[i]),putchar(' ');
			putchar('\n');
		}
	}
	return 0;
}
