#include <bits/stdc++.h>
using namespace std;

const int MXN = 250;

int c, t, m, n, a[MXN], b[MXN], op[MXN];
bool ok;
vector< int > tmp;

int read(){
	int x = 0;
	char c = getchar();
	for(;c < '0' || c > '9';) c = getchar();
	for(;c >= '0' && c <= '9';c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
	return x;
}

void dfs(int nw, vector< int > a){
	int i;
	if(nw == n - m){
		for(i = 0;i < m;++i)
			if(a[i] != b[i]) return;
		ok = 1;
		puts("Yes");
		for(i = 0;i < nw;++i) printf("%d ", op[i]);
		putchar('\n');
		return;
	}
	op[nw] = 1;
	vector< int > tmp;
	tmp.clear();
	for(i = 2;i < (int)a.size();++i) tmp.push_back(a[i]);
	tmp.push_back(a[0] ^ a[1]);
	dfs(nw + 1, tmp);
	if(ok) return;
	op[nw] = 2;
	tmp.clear();
	tmp.push_back(a[a.size() - 2] ^ a.back());
	for(i = 0;i + 2 < (int)a.size();++i) tmp.push_back(a[i]);
	dfs(nw + 1, tmp);
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int i;
	c = read();
	for(t = read();t;--t){
		n = read();
		m = read();
		for(i = 0;i < n;++i) a[i] = read();
		for(i = 0;i < m;++i) b[i] = read();
		if(m == 1){
			int sum = 0;
			for(i = 0;i < n;++i) sum ^= a[i];
			if(sum != b[i]) puts("No");
			else{
				puts("Yes");
				for(i = 1;i < n;++i) printf("1 ");
				putchar('\n');
			}
			continue;
		}
		ok = 0;
		tmp.clear();
		for(i = 0;i < n;++i) tmp.push_back(a[i]);
		dfs(0, tmp);
		if(!ok) puts("No");
	}
	return 0;
}
