#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e18 + 7;
char buf[1<<20],*p1,*p2;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf,1,1<<20,stdin),p1 == p2) ? 0 : *p1++)
template <typename T>
inline void read(T& x){
	x = 0;
	int f = 1;
	char ch = gc();
	while(!isdigit(ch)){
		if(ch == '-') f = -1;
		ch = gc();
	}
	while(isdigit(ch)){
		x = (x << 1) + (x << 3) + ch - '0';
		ch = gc();
	}
	x *= f;
}
int c,n,m;
int deg[200010],xx;
int FFF(int s,int t){
	if(s == t) return 1;
	if(s == xx) return 2;
	if(t == xx) return 2;
	return 3;
}
typedef unsigned long long ull;
ull FF(ull x){
	x ^= (x << 17);
	x ^= (x >> 7);
	x ^= (x << 13);
	return x;
}
ull hsh1[200010];
int mxd1[200010],p[200010];
vector<int>vc[200010],to[200010],TO[200010];
int rk1[200010],tot = 0;
void dfs1(int u,int fa){
	p[u] = fa;
	mxd1[u] = 0;
	hsh1[u] = 1;
	for(auto v : to[u]){
		if(v == fa) continue;
		TO[u].push_back(v);
		dfs1(v,u);
		hsh1[u] += FF(hsh1[v]);
		mxd1[u] = max(mxd1[u],mxd1[v] + 1);
	}
	vc[mxd1[u]].push_back(u);
}
int pre[200010],nxt[200010];
void dfs2(int u,int fa){
	pre[0] = -1,nxt[(int)TO[u].size() + 1] = -1;
	for(int i = 0; i < (int)TO[u].size(); i++){
		pre[i + 1] = max(pre[i],mxd1[TO[u][i]]);
	}
	for(int i = (int)TO[u].size() - 1; i >= 0; i--){
		nxt[i + 1] = max(nxt[i + 2],mxd1[TO[u][i]]);
	}
	for(int i = 0; i < (int)TO[u].size(); i++){
		mxd1[TO[u][i] + n] = max(mxd1[u + n],max(pre[i],nxt[i + 2])) + 1;
		hsh1[TO[u][i] + n] = hsh1[u] - FF(hsh1[TO[u][i]]) + FF(hsh1[u + n]);
	}
	for(int i = 0; i < (int)TO[u].size(); i++){
		int v = TO[u][i] + n;
		if(u != 1) TO[v].push_back(u + n);
		for(int j = 0; j < (int)TO[u].size(); j++){
			if(i == j) continue;
			TO[v].push_back(TO[u][j]);
		}
	}
	for(auto v : TO[u]){
		dfs2(v,u);
	}
	if(u != 1) vc[mxd1[u + n]].push_back(u + n);
}
bool cmp(int x,int y){
	if(mxd1[x] ^ mxd1[y]) return mxd1[x] > mxd1[y];
	if(hsh1[x] == hsh1[y]) return x > y;
	if(rk1[x]) return rk1[x] < rk1[y];
	int szx = (int)TO[x].size(),szy = (int)TO[y].size();
	for(int i = 0; i < min(szx,szy); i++){
		if(hsh1[TO[x][i]] ^ hsh1[TO[y][i]]){
			return cmp(TO[x][i],TO[y][i]);
		}
	}
	if(szx == szy) assert(0);
	return szx > szy;
}
int calc(int x,int y){ 
	if(mxd1[x] ^ mxd1[y]) return mxd1[x] > mxd1[y];
	if(hsh1[x] == hsh1[y]) return 0;
	return cmp(x,y);
}
int f[200010];
int oq[200010][20],dep[200010];
void DFS(int u,int fa){
	dep[u] = dep[oq[u][0] = fa] + 1;
	for(int i = 1; i < 20; i++) oq[u][i] = oq[oq[u][i - 1]][i - 1];
	for(auto v : to[u]){
		if(v == fa) continue;
		DFS(v,u);
	}
}
int LCA(int u,int v){
	if(dep[u] <= dep[v]) swap(u,v);
	for(int i = 19; i >= 0; i--) if(dep[oq[u][i]] >= dep[v]) u = oq[u][i];
	if(u == v) return u;
	for(int i = 19; i >= 0; i--) if(oq[u][i] ^ oq[v][i]) u = oq[u][i],v = oq[v][i];
	return oq[u][0];
}
int dis(int u,int v){
	return dep[u] + dep[v] - 2 * dep[LCA(u,v)];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(c);
	if(c == 1){
		read(n);
		for(int i = 1,u,v; i < n; i++){
			read(u),read(v);
			deg[u]++,deg[v]++;
		}
		xx = 0;
		for(int i = 1; i <= n; i++) if(deg[i] == n - 1) xx = i;
		read(m);
		int s,t,ox,oy,r;
		while(m--){
			read(s),read(t),read(ox),read(oy),read(r);
			int ans = 0;
			vector<int>X,Y;
			if(!ox) X.push_back(s);
			else{
				if(s == t) X.push_back(s);
				else if(s == xx || t == xx) X.push_back(s),X.push_back(t);
				else X.push_back(s),X.push_back(t),X.push_back(xx);
			}
			if(!oy) Y.push_back(t);
			else{
				if(s == t) Y.push_back(s);
				else if(s == xx || t == xx) Y.push_back(s),Y.push_back(t);
				else Y.push_back(s),Y.push_back(t),Y.push_back(xx);
			}
			for(auto x : X) for(auto y : Y) ans += (FFF(x,y) <= r);
			printf("%lld\n",ans);
		}
		return 0;
	}
	if(c == 2){
		read(n);
		mxd1[n + 1] = -1;
		hsh1[n + 1] = 0;
		for(int i = 1,u,v; i < n; i++){
			read(u),read(v);
			to[u].push_back(v),to[v].push_back(u);
		}
		DFS(1,0);
		read(m);
		int s,t,ox,oy,r;
		while(m--){
			read(s),read(t),read(ox),read(oy),read(r);
			if(ox && oy){
				printf("%lld\n",dis(s,t) + 1);
			}
			else if(ox || oy){
				printf("1\n");
			}
			else{
				printf("%lld\n",(s == t));
			}
		}
		return 0;
	}
	read(n);
	mxd1[n + 1] = -1;
	hsh1[n + 1] = 0;
	for(int i = 1,u,v; i < n; i++){
		read(u),read(v);
		to[u].push_back(v),to[v].push_back(u);
	}
	dfs1(1,0);
	dfs2(1,0);
	for(int x = 0; x <= n; x++){
		if(vc[x].empty()) break;
		for(auto oo : vc[x]){
			sort(TO[oo].begin(),TO[oo].end(),cmp);
		}
		sort(vc[x].begin(),vc[x].end(),cmp);
		tot = 1;
		rk1[vc[x][0]] = 1;
		for(int i = 1; i < (int)vc[x].size(); i++){
			if(hsh1[vc[x][i]] ^ hsh1[vc[x][i - 1]]) tot++;
			rk1[vc[x][i]] = tot;
		}
	}
	vector<int>vcc;
	for(int i = 1; i <= n; i++) vcc.push_back(i);
	for(int i = n + 2; i <= n + n; i++) vcc.push_back(i);
	sort(vcc.begin(),vcc.end(),cmp);
	tot = 0;
	for(int i = 0; i < (int)vcc.size(); i++){
//		printf("! %lld\n",vcc[i]);
		if((i == 0) || (hsh1[vcc[i]] ^ hsh1[vcc[i - 1]])){
			f[vcc[i]] = tot;
		} 
		else f[vcc[i]] = f[vcc[i - 1]];
		if(vcc[i] <= n) tot++;
	}
	read(m);
	int s,t,ox,oy,r;
	while(m--){
		read(s),read(t),read(ox),read(oy),read(r);
		if(s == 1){
			printf("%lld\n",(f[t] + 1 <= r));
			continue;
		}
		if(s == t){
			printf("%lld\n",(1 <= r));
			continue;
		}
		vector<int>pp;
		int x = s;
		bool flag = 0;
		while(x != 1) pp.push_back(x),x = p[x],flag |= (x == t);
		if(!flag){
			int ans = f[t] + 1;
			for(auto oo : pp) ans -= calc(oo,t);
			for(auto oo : pp) ans += calc(oo + n,t);
			printf("%lld\n",(ans <= r));
		}
		else{
			int ans = -1,idd = -1;
			for(auto oo : pp){
				if(p[oo] == t){
					idd = n + oo;
					break;
				}
			}
			ans = f[idd] + 1;
//			printf("? %lld %lld\n",idd,f[idd]);
			for(auto oo : pp) ans -= calc(oo,idd);
			ans -= calc(1,idd);
			for(auto oo : pp) ans += calc(oo + n,idd);
			ans++;
			printf("%lld\n",(ans <= r));
		}
	}
	return 0;
}
/*
0
11
1 2
1 3
2 4
2 5
4 6
6 7
3 8
8 10
3 9
9 11
*/
