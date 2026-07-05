#include <algorithm>
#include <cstring>
#include <cstdio>
#include <vector>
using namespace std;

int n; vector <int> g[100005];

namespace baoli_5_6 {
	struct QWQ {
		vector <int> v;
	}qwq[2005];

	inline bool dengyu(const QWQ &a , const QWQ &b){
		if(a.v.size() != b.v.size()) return 0;
		for(int i = 0 , le = a.v.size();i < le;i++)
			if(a.v[i] != b.v[i] && !dengyu(qwq[a.v[i]] , qwq[b.v[i]])) return 0;
		return 1;
	}

	inline bool dayu(const QWQ &a , const QWQ &b){
		for(int i = 0 , le = min(a.v.size() , b.v.size());i < le;i++){
			if(dayu(qwq[a.v[i]] , qwq[b.v[i]])) return 1;
			else if(a.v[i] != b.v[i] && !dengyu(qwq[a.v[i]] , qwq[b.v[i]])) return 0;
		}
		return a.v.size() > b.v.size();
	}

	inline bool cmp(int a , int b){ return dayu(qwq[a] , qwq[b]); }

	void dfs(int x , int fa){
		for(int nxt : g[x]) if(nxt != fa){
			dfs(nxt , x);
			qwq[x].v.push_back(nxt);
		}
		if(qwq[x].v.empty()) return ;
		sort(qwq[x].v.begin() , qwq[x].v.end() , cmp);
	}	

	int tmp[2005] , f[2005][2005];
	void solve(){
		int m; scanf("%d" , &m);
		for(int x = 1;x <= n;x++){
			for(int i = 1;i <= n;i++) qwq[i].v.clear();
			dfs(x , 0); 
			for(int i = 1;i <= n;i++) tmp[i] = i;
			sort(tmp + 1 , tmp + 1 + n , cmp);
			int lt = 1;
			for(int i = 2;i <= n;i++){
				if(!dengyu(qwq[tmp[i]] , qwq[tmp[i - 1]])){
					for(int j = lt;j < i;j++) f[x][tmp[j]] = lt;
					lt = i;
				}
			}
			for(int j = lt;j <= n;j++) f[x][tmp[j]] = lt;
		}
		while(m--){
			int s , t , _ , r; scanf("%d%d%d%d%d" , &s , &t , &_ , &_ , &r);
			printf("%d\n" , f[s][t] <= r);
		}
	}
}

namespace A {
	int rt , r;

	inline int count(int s , int t){
		if(s == rt) return t == rt? (1 <= r) : (2 <= r);
		return (t == s? (1 <= r) : (t == rt? (2 <= r) : (3 <= r)));
	}

	int tmp1[10] , tmp2[10] , cnt1 , cnt2;
	void solve(){
		for(int i = 1;i <= n;i++) if(g[i].size() > 1){ rt = i; break; }
		int m; scanf("%d" , &m);
		while(m--){
			int s , t , ox , oy;
			scanf("%d%d%d%d%d" , &s , &t , &ox, &oy , &r);
			cnt1 = cnt2 = 0;
			if(ox == 1){
				tmp1[++cnt1] = s;
				if(s != t) tmp1[++cnt1] = t; 
				if(s != rt && t != rt) tmp1[++cnt1] = rt;
			}
			else tmp1[++cnt1] = s;
			if(oy == 1){
				tmp2[++cnt2] = s;
				if(s != t) tmp2[++cnt2] = t;
				if(s != rt && t != rt) tmp2[++cnt2] = rt;
			}
			else tmp2[++cnt2] = t;
			int ans = 0;
			for(int i = 1;i <= cnt1;i++) for(int j = 1;j <= cnt2;j++)
				ans += count(tmp1[i] , tmp2[j]);
			printf("%d\n" , ans);
		}
	}
}

namespace test2 {
	int dep[100005] , siz[100005] , top[100005] , son[100005] , faa[100005];
	void dfs1(int x , int fa , int d){
		dep[x] = d; faa[x] = fa; siz[x] = 1;
		for(int nxt : g[x]) if(nxt != fa){
			dfs1(nxt , x , d + 1);
			siz[x] += siz[nxt];
			if(siz[nxt] > siz[son[x]]) son[x] = nxt;
		}
	}

	void dfs2(int x , int tp){
		top[x] = tp;
		if(son[x]) dfs2(son[x] , tp);
		for(int nxt : g[x]) if(nxt != faa[x] && nxt != son[x]) dfs2(nxt , nxt);
	}

	int lca(int x , int y){
		if(x == y) return x;
		while(top[x] != top[y]){
			if(dep[top[x]] > dep[top[y]]) x = faa[top[x]];
			else y = faa[top[y]];
		}
		return dep[x] < dep[y]? x : y;
	}

	void solve(){
		dfs1(1 , 0 , 1); dfs2(1 , 1);
		int m; scanf("%d" , &m);
		while(m--){
			int s , t , ox , oy , r;
			scanf("%d%d%d%d%d" , &s , &t , &ox , &oy , &r);
			if(s == t){ puts("1"); continue; }
			if(ox == 1 && oy == 1){
				int l = lca(s , t);
				printf("%d\n" , dep[s] + dep[t] - dep[l] - dep[l] + 1);
			}
			else printf("%d\n" , (ox || oy));
		}
	}
}

int main(void){
	freopen("industry.in" , "r" , stdin);
	freopen("industry.out" , "w" , stdout);
	int c; scanf("%d" , &c);
	scanf("%d" , &n);
	for(int i = 1 , u , v;i < n;i++){
		scanf("%d%d" , &u , &v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(5 <= c && c <= 8){ baoli_5_6::solve(); return 0; }
	if(c == 1){ A::solve(); return 0; }
	if(c == 2){ test2::solve(); return 0; }
	return 0;
}