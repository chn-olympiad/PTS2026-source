#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 5;
int c;
int n, m;
int top, head[N], nxt[N << 1], to[N << 1];
void add(int u, int v){
	to[++top] = v;
	nxt[top] = head[u];
	head[u] = top;
	return void(); 
}
int a[20][20];
struct node{
	int id, val;
	bool operator <(const node x)const{return val < x.val;}
}rk[20];
void Solve(int id, int pre){
	a[id][0] = 1;
	a[id][1] = id;
	for(int e = head[id]; e; e = nxt[e]){
		int j = to[e];
		if(j == pre)continue;
		Solve(j, id); 
		for(int i = 1; i <= a[j][0]; i++)a[id][++a[id][0]] = a[j][i];
	}
	sort(a[id] + 1, a[id] + a[id][0] + 1);
	int val = 0;
	for(int i = 1; i <= n; i++)val = val * 11ll + a[id][i];
	rk[id] = node{id, val};
	return void();
}
signed main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for(int i = 1; i < n; i++){
		int u, v;
		cin >> u >> v;
		add(u, v);
		add(v, u);
	} 
	if(c != 5 && c != 6)while(1)cout << "I am hungry!!!!!!!!!!!!!!!!!"; 
	else{
		cin >> m;
		for(int i = 1; i <= m; i++){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			Solve(s, 0);
			sort(rk + 1, rk + n + 1);
			int rank = 1;
			while(rk[rank].id != t)rank++;
			if(rank > r)puts("0");
			else puts("1");
		}
		
	}
	return 0;
}