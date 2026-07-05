#include <bits/stdc++.h>
#define LF putchar('\n')
#define SP putchar(' ')
#define ll unsigned long long
#define ui unsigned int
#define N 1000005
#define M 1000005
#define INF 0x3f3f3f3f
#define mod 1000000007
using namespace std;
template<typename T> void read(T& x) {
	x=0; char ch=getchar(); bool f=false; while(ch<'0' || ch>'9') { if(ch=='-') f=true; ch=getchar(); }
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch&15), ch=getchar(); if(f) x=-x; 
}
template<typename T, typename... Args> void read(T& x, Args&... args) { read(x); read(args...); }
template<typename T> void write(T x) {
	if(x==0) { putchar('0'); return ; } if(x<0) { putchar('-'); x=-x; }
	ui a[25], c=0; while(x) a[++c]=x%10, x/=10; while(c) putchar(a[c--]|48);
}
template<typename T, typename... Ts> void write(T x, Ts... args) { write(x); if(sizeof...(args)!=0) { SP; write(args...); } }
ui n, m, a[N], b[N], ans[N];
deque<ui> q;
bool dfs(const ui x) {
	if(x>n-m) {
		while(q.size())
			q.pop_back();
		for(ui i=1; i<=n; ++i)
			q.push_back(a[i]);
		for(ui i=1; i<x; ++i) {
			if(ans[i]==2) {
				const ui t=q.back();
				q.pop_back();
				q.push_front(t^q.back());
				q.pop_back();
			}
			else {
				const ui t=q.front();
				q.pop_front();
				q.push_back(t^q.front());
				q.pop_front();
			}
		}
		ui c=0;
		while(q.size()) {
			if(q.front()!=b[++c])
				break;
			q.pop_front();
		}
		if(q.empty()) {
			puts("Yes");
			for(ui i=1; i<x; ++i)
				write(ans[i]), SP;
			LF;
			return true;
		}
		return false;
	}
	ans[x]=1;
	if(dfs(x+1))
		return true;
	ans[x]=2;
	return dfs(x+1);
}
void solve() {
	read(n, m);
	for(ui i=1; i<=n; ++i)
		read(a[i]);
	for(ui i=1; i<=m; ++i)
		read(b[i]);
	if(!dfs(1))
		puts("No");
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ui c, T;
	read(c, T);
	while(T--)
		solve();
	return 0;
}
