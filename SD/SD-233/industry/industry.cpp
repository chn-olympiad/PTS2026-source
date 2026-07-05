#include <bits/stdc++.h>
using namespace std;
#define getc getchar
inline long long read(){
	char c = getc() , f = 1;
	while (c > '9' || c < '0'){
		if (c == '-')f = -1;
		c = getc();
	}
	long long p = 0;
	while (c >= '0' && c <= '9'){
		p = p * 10 + c - '0';
		c = getc();
	}
	return p * f;
}
struct edge{int to , nxt;}e[200005];
int head[100005] , cnt , n , q , _id , deg[100005];
inline void add(int u , int v){
	e[++cnt].to = v;
	e[cnt].nxt = head[u];
	head[u] = cnt;
}
namespace jvhua{
	int rt;
	inline int f(int x , int y){
		if (x == rt){
			if (x == y)return 1;
			return 2;
		}else{
			if (x == y)return 1;
			if (y == rt)return 2;
			return 3;
		}
	}
	inline void mian(){
		for (int i = 1;i <= n;++i)
			if (deg[i] > deg[rt])
				rt = i;
		while (q--){
			int u = read() , v = read() , o1 = read() , o2 = read() , val = read();
			vector <int> v1 , v2;
			v1.push_back(u);
			v2.push_back(v);
			if (o1 && u != v){
				v1.push_back(v);
				if (u != rt && v != rt)v1.push_back(rt);
			}
			if (o2 && u != v){
				v2.push_back(u);
				if (u != rt && v != rt)v2.push_back(rt);
			}
			int ans = 0;
			for (auto x : v1){
				for (auto y : v2){
					ans += (f(x , y) <= val);
				}
			}
			printf ("%d\n" , ans);
		}

	}
}
namespace liuchengao{
	int fa[100005] , tp[100005] , siz[100005] , dep[100005] , heavy[100005];
	void dfs(int u , int fa){
		liuchengao::fa[u] = fa;
		dep[u] = dep[fa] + 1;
		siz[u] = 1;
		for (int i = head[u];i;i = e[i].nxt){
			int to = e[i].to;
			if (to != fa){
				dfs(to , u);
				siz[u] += siz[to];
				if (siz[to] > siz[heavy[u]])heavy[u] = to;
			}
		}
	}
	void dfs1(int u , int top){
		tp[u] = top;
		if (heavy[u])dfs1(heavy[u] , top);
		for (int i = head[u];i;i = e[i].nxt){
			int to = e[i].to;
			if (!tp[to])dfs1(to , to);
		}
	}
	inline int lca(int u , int v){
		while (tp[u] != tp[v]){
			if (dep[tp[u]] < dep[tp[v]])swap(u , v);
			u = fa[tp[u]];
		}
		if (dep[u] > dep[v])swap(u , v);
		return u;
	}
	inline int dis(int u , int v){
		int l = lca(u , v);
		return dep[u] + dep[v] - dep[l] * 2 + 1;
	}
	inline void mian(){
		dfs(1 , 0);
		dfs1(1 , 1);
		while (q--){
			int u = read() , v = read() , o1 = read() , o2 = read() , val = read();
			if (u == v){
				puts("1");
				continue;
			}
			if (o1 && o2)printf ("%d\n" , dis(u , v));
			else if (o1 || o2)puts("1");
			else puts("0");
		}
	}
}
namespace bf{
	vector <int> v[100005];
	void dfs(int u , int fa){
		v[u].clear();
		vector <vector <int> > vv;
		for (int i = head[u];i;i = e[i].nxt){
			int to = e[i].to;
			if (to != fa){
				dfs(to , u);
				vv.push_back(v[to]);
			}
		}
		sort (vv.begin() , vv.end() , greater <vector <int> >());
		for (auto x : vv){
			for (auto xx : x){
				v[u].push_back(xx);
			}
		}
		if (v[u].empty()){
			v[u].push_back(1);
			v[u].push_back(-1);
		}else{
			v[u][0]++;
			v[u][v[u].size() - 1]--;
		}
	}
	inline void mian(){
		while (q--){
			int u = read() , v = read() , o1 = read() , o2 = read() , val = read();
			if (u == v){
				puts("1");
				continue;
			}
			dfs(u , 0);
			int ans = 1 , num = 1;
			/*for (int i = 1;i <= n;++i){
				printf ("	%d\n" , i);
				for (auto x : bf::v[i])printf ("%d " , x);
				puts("");
			}*/
			for (int i = 1;i <= n;++i){
				if (bf::v[i] > bf::v[v]){
					num++;
					if (num > val){
						ans = 0;
						break;
					}
				}
			}
			printf ("%d\n" , ans);
		}
	}
}
namespace d2{
	int fa[100005] , tp[100005] , siz[100005] , dep[100005] , heavy[100005];
	void dfs(int u , int fa){
		d2::fa[u] = fa;
		dep[u] = dep[fa] + 1;
		siz[u] = 1;
		for (int i = head[u];i;i = e[i].nxt){
			int to = e[i].to;
			if (to != fa){
				dfs(to , u);
				siz[u] += siz[to];
				if (siz[to] > siz[heavy[u]])heavy[u] = to;
			}
		}
	}
	void dfs1(int u , int top){
		tp[u] = top;
		if (heavy[u])dfs1(heavy[u] , top);
		for (int i = head[u];i;i = e[i].nxt){
			int to = e[i].to;
			if (!tp[to])dfs1(to , to);
		}
	}
	inline int lca(int u , int v){
		while (tp[u] != tp[v]){
			if (dep[tp[u]] < dep[tp[v]])swap(u , v);
			u = fa[tp[u]];
		}
		if (dep[u] > dep[v])swap(u , v);
		return u;
	}
	inline int dis(int u , int v){
		int l = lca(u , v);
		return dep[u] + dep[v] - dep[l] * 2;
	}
	vector <int> v[100005];
	void dfs2(int u , int fa){
		v[u].clear();
		vector <vector <int> > vv;
		for (int i = head[u];i;i = e[i].nxt){
			int to = e[i].to;
			if (to != fa){
				dfs2(to , u);
				vv.push_back(v[to]);
			}
		}
		sort (vv.begin() , vv.end() , greater <vector <int> >());
		for (auto x : vv){
			for (auto xx : x){
				v[u].push_back(xx);
			}
		}
		if (v[u].empty()){
			v[u].push_back(1);
			v[u].push_back(-1);
		}else{
			v[u][0]++;
			v[u][v[u].size() - 1]--;
		}
	}
	int dis1[100005] , dis2[100005];
	inline void mian(){
		dfs(1 , 0);
		dfs1(1 , 1);
		int mxd = 0 , u = 0 , v = 0;
		for (int i = 2;i <= n;++i){
			int dd = dis(1 , i);
			if (dd > mxd){
				mxd = dd;
				u = i;
			}
		}
		mxd = 0;
		for (int i = 1;i <= n;++i){
			int dd = dis(u , i);
			if (dd > mxd){
				mxd = dd;
				v = i;
			}
		}
		for (int i = 1;i <= n;++i){
			dis1[i] = dis(u , i);
			dis2[i] = dis(v , i);
		}
		mxd = dis1[v];
		int mid = 0;
		for (int i = 1;i <= n;++i){
			if (dis1[i] + dis2[i] == mxd && dis1[i] == dis2[i]){
				mid = i;
				break;
			}
		}
		//cerr << u << ' ' << v << ' ' << mxd << ' ' << mid << endl;
		vector <int> mx;
		if (mid){
			dfs2(mid , 0);
			for (int i = 1;i <= n;++i)
				if (i != mid)
					mx = max(mx , d2::v[i]);
		}
		//int __num = 0;
		while (q--){
			//__num++;
			int u = read() , v = read() , o1 = read() , o2 = read() , val = read();
			if (u == v){
				puts("1");
				continue;
			}
			bool ff = 0;
			if (fa[u] == v || fa[v] == u){
				if (u == mid){
					if (d2::v[v] == mx){
						puts("1");
						ff = 1;
					}
				}else{
					/*if (__num == 12394){
						cerr << dis1[u] << ' ' << dis2[u] << endl;
						cerr << dis1[v] << ' ' << dis2[v] << endl;
					}*/
					if (dis1[u] > dis2[u]){
						if (dis1[v] == dis1[u] - 1){
							puts("1");
							ff = 1;
						}
					}else{
						if (dis2[v] == dis2[u] - 1){
							puts("1");
							ff = 1;
						}
					}
				}
			}
			if (!ff)puts("0");
		}
	}
}
signed main(){
	freopen ("industry.in" , "r" , stdin);
	freopen ("industry.out" , "w" , stdout);
	_id = read();
	n = read();
	for (int i = 1;i < n;++i){
		int u = read() , v = read();
		add(u , v);
		add(v , u);
		deg[u]++;
		deg[v]++;
	}
	q = read();
	if (_id == 1){
		jvhua::mian();
		return 0;
	}
	if (_id == 2){
		liuchengao::mian();
		return 0;
	}
	if (_id == 3 || _id == 4){
		d2::mian();
		return 0;
	}
	if (_id <= 11){
		bf::mian();
		return 0;
	}
	return 0;
}
/*
g++ industry.cpp -o a -Wall -O2 -std=gnu++14

TeamA$2026SX_Day2*AC~

5
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
1
8 10 0 0 3

49252 29803 0 0 2

100 + 2 + 32
会赢吗？
会的！
一定会的！ 

cancan1234
2020 ~ 2026

go to cyyz
*/
