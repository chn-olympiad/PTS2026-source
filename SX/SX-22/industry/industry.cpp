#include<bits/stdc++.h>
using namespace std;

int ans[2010][2010];

struct hsu{
	int to, nxt, w;
}edge[200010];

int head[100010], h = 0;
void add(int u, int v, int w){
	h++;
	edge[h].to = v;
	edge[h].w = w;
	edge[h].nxt = head[u];
	head[u] = h;
}

struct oo{
	int siz, dep, cnt;
}tre[200010];

int mdep = INT_MIN;
void solve(int x, int fa){
	tre[x].cnt = x;
	tre[x].siz = 1;
	tre[x].dep = 0;
	mdep = max(tre[x].dep, mdep);
	for(int i = head[x]; i; i = edge[i].nxt){
		int y = edge[i].to;
		if(y == fa){
			continue;
		}
		solve(y, x);
		tre[x].siz += tre[y].siz;
		tre[x].dep = max(tre[x].dep, tre[y].dep+1);
	}
}

bool cmp(oo q, oo p){
	if(q.dep == p.dep){
		return q.siz > p.siz;
	}
	return q.dep > p.dep;
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int C;
	cin>>C;
	int n;
	cin>>n;
	for(int i = 1; i < n; i++){
		int a, b;
		cin>>a>>b;
		add(a, b, 1);
		add(b, a, 1);
	}
	tre[0].dep = 0;
	for(int i = 1; i <= n; i++){
		mdep = INT_MIN;
		solve(i, 0);
//		for(int j = 1; j <= n; j++){
//			tre[j].dep = mdep - tre[j].dep+1;
//		}
		sort(tre+1, tre+1+n, cmp);
		int ct = 1;
//		cout<<i<<": ";
		for(int j = 1; j <= n; j++){
			if(tre[j].dep == tre[j-1].dep && tre[j].siz == tre[j-1].siz && j != 1){
				ct--;
			}
			ans[i][tre[j].cnt] = ct;
//			cout<<tre[j].cnt<<","<<ct<<" ";
			ct++;
		}
//		cout<<endl;
	}
	int q;
	cin>>q;
	for(int i = 1; i <= q; i++){
		int s, t, ox, oy, r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox == oy && ox == 0){
			if(ans[s][t] <= r){
				cout<<1<<endl;
			}else{
				cout<<0<<endl;
			}
		}else{
//			cout<<"WoBuHui!";
		}
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

18 5 0 0 13

*/