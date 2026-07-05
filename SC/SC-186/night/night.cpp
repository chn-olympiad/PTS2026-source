#include<bits/stdc++.h>
using namespace std;
template<typename T> inline void read(T &x){
	T s = 0; int st = 1; char c = getchar();
	while(c < '0' || c > '9') (c == '-') && (st = -1), c = getchar();
	while(c >= '0' && c <= '9') s = (s << 3) + (s << 1) + (c ^ 48), c = getchar();
	x = s * st;
}
template<typename T, typename ...Args> inline void read(T &x, Args &...args){
	read(x); read(args...);
}
template<typename T> inline void write(T x){
	if(x < 0) putchar('-'), x = -x;
	if(x > 9) write(x / 10);
	putchar(x % 10 + 48);
}
#define LL long long
#define PII pair<int, int>
const int N = 255;
int n, m;
int a[N], b[N];
bool can;
void dfs(deque<int> &q, const string &s){
	if(can) return;
	if(q.size() == m){
		int j = 1;
		for(int i : q){
			if(i != b[j]) return;
			++j; 
		}
		puts("Yes");
		for(int i = 0; i < s.size(); ++i){
			putchar(s[i]); putchar(' ');
		}
		putchar('\n');
		can = 1;
		return;
	}
	int t1, t2;
	t1 = q.front(); q.pop_front(); t2 = q.front(); q.pop_front();
	q.push_back(t1 ^ t2);
	dfs(q, s + '1');
	if(can) return;
	q.push_front(t2); q.push_front(t1); q.pop_back();
	t1 = q.back(); q.pop_back(); t2 = q.back(); q.pop_back();
	q.push_front(t1 ^ t2);
	dfs(q, s + '2');
	q.pop_front();
	q.push_back(t2); q.push_back(t1);
}
inline void run(){
	read(n, m);
	deque<int> q;
	for(int i = 1; i <= n; ++i){
		read(a[i]);
		q.push_back(a[i]);
	}
	for(int i = 1; i <= m; ++i){
		read(b[i]);
	}
	can = 0;
	dfs(q, "");
	if(!can){
		puts("No");
	}
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, T;
	read(c, T);
	while(T--) run();
	return 0;
}
