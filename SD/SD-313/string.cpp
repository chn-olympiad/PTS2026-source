#include <bits/stdc++.h>
using namespace std;
inline int read() {
	char c = getchar();
	int x = 0, f = 1;
	while(!isdigit(c)) {
		if(c == '-')
			f = -1;
		c = getchar();
	}
	while(isdigit(c)) {
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * f;
} 
const int N = 205;
string s, nows, tmps, str;
int c, t, n, k;
struct Node {
	int sit, cnt, len;
};
queue<Node> q;
bool bfs() {
	int tim = 0;
	while(q.size()) q.pop();
	int res = 0;
	for(int i = n - 1; i >= 0; --i)
		res = (res << 1) + s[i] - '0';
	q.push((Node) {res, n * (n + 1) / 2 - 1, n});
	while(!q.empty()) {
		if(++tim >= (1 << 15))
			return false;
		Node tmp = q.front();
		int sum = 0;
		q.pop();
		nows = "";
		for(int i = 0; i < tmp.len; ++i) {
			if((1 << i) & tmp.sit)
				nows += '1';
			else
				nows += '0';
		}
		tmps = '1' + nows;
		str = "";
		for(int i = 0; i <= tmp.len; ++i) {
			str += tmps[i];
			if(str < s) ++sum;
		}
		if(tmp.cnt + sum < k)
			q.push((Node) {(tmp.sit << 1) + 1, tmp.cnt + sum, tmp.len + 1});
		else if(tmp.cnt + sum == k) {
			cout << tmps << '\n';
			return true;
		}
		sum = 0;
		tmps = nows + '1';
		str = "";
		for(int i = tmp.len; i >= 0; --i) {
			str = tmps[i] + str;
			if(str < s) ++sum;
		}
		if(tmp.cnt + sum < k)
			q.push((Node) {(1 << tmp.len) + tmp.sit, tmp.cnt + sum, tmp.len + 1});
		else if(tmp.cnt + sum == k) {
			cout << tmps << '\n';
			return true;
		}
		sum = 0;
		tmps = '0' + nows;
		str = "";
		for(int i = 0; i <= tmp.len; ++i) {
			str += tmps[i];
			if(str < s) ++sum;
		}
		if(tmp.cnt + sum < k)
			q.push((Node) {(tmp.sit << 1), tmp.cnt + sum, tmp.len + 1});
		else if(tmp.cnt + sum == k) {
			cout << tmps << '\n';
			return true;
		}
		sum = 0;
		tmps = nows + '0';
		str = "";
		for(int i = tmp.len; i >= 0; --i) {
			str = tmps[i] + str;
			if(str < s) ++sum;
		}
		if(tmp.cnt + sum < k)
			q.push((Node) {tmp.sit, tmp.cnt + sum, tmp.len + 1});
		else if(tmp.cnt + sum == k) {
			cout << tmps << '\n';
			return true;
		}
	}
	return false;
}
void solve() {
	n = read(), k = read();
	cin >> s;
	if(c >= 1 && c <= 3) {
		bool tp = bfs();
		if(!tp) {
			puts("Impossible");
			return ;
		}
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	c = read(), t = read();
	while(t--) 
		solve();
	return 0;
}
