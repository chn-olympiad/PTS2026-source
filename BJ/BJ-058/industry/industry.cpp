#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
const int MAXN = 1e5 + 5;
const int P = 998244389;
int C;
int n,m;
vector<int> G[MAXN];
int F[MAXN][20],dep[MAXN];
vector<int> vec[MAXN];
vector<ull> hsh[MAXN];
vector<int> ndep[MAXN];
int maxdep,cur_dep;
int rk[MAXN],nrk[MAXN];

int check_juhua(int x,int y){
	if (G[x].size() == 1){
		if (y == x)return 1;
		else if (G[y].size() == 1)return 3;
		else return 2;
	}else{
		if (y == x)return 1;
		return 2;
	}
}

void juhua(){
	int x = 0;
	for (int i = 1;i <= n;i ++)
		if ((int)G[i].size() == n - 1){
			x = i;
			break;
		}
	while (m --){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		vector<int> px,py;
		if (ox == 0)px.push_back(s);
		else{
			if (G[s].size() < G[t].size())swap(s,t);
			if (s == x){
				px.push_back(s);
				if (t != s)px.push_back(t);
			}else{
				px.push_back(s);
				px.push_back(x);
				px.push_back(t);
			}
		}

		if (oy == 0)py.push_back(t);
		else{
			if (G[s].size() < G[t].size())swap(s,t);
			if (s == x){
				py.push_back(s);
				if (t != s)py.push_back(t);
			}else{
				py.push_back(s);
				py.push_back(x);
				py.push_back(t);
			}
		}

		int ans = 0;
		for (auto i : px)
			for (auto j : py){
				ans += check_juhua(i,j) <= r;
				// printf("(%d,%d) %d\n",i,j,check_juhua(i,j));
			}
		printf("%d\n",ans);
	}
}

void init(int x,int fa){
	dep[x] = dep[fa] + 1;
	for (auto y : G[x]){
		if (y == fa)continue;
		F[y][0] = x;
		for (int i = 1;i <= 19;i ++)
			F[y][i] = F[F[y][i - 1]][i - 1];
		init(y,x);
	}
}

int LCA(int x,int y){
	if (dep[x] < dep[y])swap(x,y);
	for (int i = 19;i >= 0;i --)
		if (dep[F[x][i]] >= dep[y])
			x = F[x][i];
	if (x == y)return y;
	for (int i = 19;i >= 0;i --)
		if (F[x][i] != F[y][i])
			x = F[x][i],y = F[y][i];
	return F[x][0];
}

void r1(){
	while (m --){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if (ox == 0 && oy == 0)printf("%d\n",s == t);
		else if (ox == 0 || oy == 0)printf("1\n");
		else printf("%d\n",dep[s] + dep[t] - (dep[LCA(s,t)] << 1) + 1);
	}
}

void dfs(int x,int fa){
	dep[x] = dep[fa] + 1;
	maxdep = max(maxdep,dep[x]);
	ndep[dep[x]].push_back(x);

	for (auto y : G[x]){
		if (y == fa)continue;
		dfs(y,x);
	}
}

inline bool cmp_node(int x,int y){
	return dep[x] > dep[y];
}

inline bool cmp_normal(int x,int y){
    return rk[x] > rk[y];
}

inline bool cmp(int x,int y){
	if (dep[x] > cur_dep && dep[y] > cur_dep)
		return rk[x] < rk[y];
	if (vec[x].empty())return vec[y].size();
	if (vec[y].empty())return false;

	size_t mn = min(vec[x].size(),vec[y].size());
	for (size_t i = 0;i < mn;i ++){
		if (rk[vec[x][i]] < rk[vec[y][i]])return true;
		if (rk[vec[x][i]] > rk[vec[y][i]])return false;
	}
	return vec[x].size() < vec[y].size();
}

void brute(){
	while (m --){
		int x,y,r;
		scanf("%d%d%*d%*d%d",&x,&y,&r);
		maxdep = 0;
		dfs(x,0);

		vector<int> nodes;
		for (cur_dep = maxdep;cur_dep >= 1;cur_dep --){
            size_t ptr = nodes.size();
			for (auto x : ndep[cur_dep]){
				for (auto y : G[x]){
					if (dep[y] < dep[x])continue;
					vec[x].push_back(y);
				}
				sort(vec[x].begin(),vec[x].end(),cmp_normal);
				nodes.push_back(x);
			}
			
			sort(nodes.begin() + ptr,nodes.end(),cmp);
            inplace_merge(nodes.begin(),nodes.begin() + ptr,nodes.end(),cmp);
			int rkcnt = 0;
			// printf("dep %d\n",cur_dep);
			for (int i = 0;i < (int)nodes.size();i ++){
				// printf("get rk for %d\n",nodes[i]);
				if (!i || cmp(nodes[i - 1],nodes[i]))nrk[nodes[i]] = ++rkcnt;
				else nrk[nodes[i]] = rkcnt;
				
			}
			for (auto it : nodes){
				rk[it] = nrk[it];
				// printf("rk %d = %d\n",it,rk[it]);
			}
		}

		// for (int i = 1;i <= n;i ++)printf("rk %d = %d\n",i,rk[i]);

		int cnt = 1;
		for (int i = 1;i <= n;i ++)
			if (rk[i] > rk[y])cnt ++;
		// printf("%d\n",cnt);
		printf("%d\n",cnt <= r);

		for (int i = 1;i <= n;i ++)ndep[i].clear(),vec[i].clear();
	}
}

int main(){
	#ifndef kevin
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	#endif
	scanf("%d%d",&C,&n);
	for (int i = 1;i < n;i ++){
		int u,v;
		scanf("%d%d",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	init(1,0);
	scanf("%d",&m);
	if (C == 1){
		juhua();
		return 0;
	}
	if (C == 2){
		r1();
		return 0;
	}
	brute();
	return 0;
}