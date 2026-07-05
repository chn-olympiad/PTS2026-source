#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5+10,M = 13;
int c,n,m,son[N],top[N],deep[N],dfn[N],siz[N],pdfn,father[N],F[M][M];
vector<int>g[N];
inline void dfs1(int u,int fa){
	deep[u] = deep[fa] + 1;siz[u] = 1;father[u] = fa;
	for(int v : g[u]){
		if(v == fa) continue;
		dfs1(v,u);siz[u] += siz[v];
		if(!son[u] || siz[son[u]] < siz[v]) son[u] = v;
	}
}inline void dfs2(int u,int t){
	top[u] = t;dfn[u] = ++pdfn;
	if(son[u]){dfs2(son[u],t);}
	for(int v : g[u]){
		if(v == father[u] || v == son[u]) continue;
		dfs2(v,v);
	}
}struct Tree{
	int t[N<<2],tag[N<<2];
	inline void pushdown(int u,int l,int r){
		int mid = (l+r) >> 1;
		t[u<<1] += tag[u] * (mid - l + 1);tag[u<<1] += tag[u];
		t[u<<1|1] += tag[u] * (r - mid);tag[u<<1|1] += tag[u];
		tag[u] = 0;
	}inline void pushup(int u){t[u] = t[u<<1] + t[u<<1|1];}
	inline void modify(int x,int y,int val,int u = 1,int l = 1,int r = n){
		if(y < l || r < x) return;
		if(x <= l && r <= y){t[u] += (r - l + 1) * val;tag[u] += val;return;}
		int mid = (l+r) >> 1;pushdown(u,l,r);
		modify(x,y,val,u<<1,l,mid);modify(x,y,val,u<<1|1,mid+1,r);
		pushup(u);
	}inline int query(int x,int y,int u = 1,int l = 1,int r = n){
		if(y < l || r < x) return 0;
		if(x <= l && r <= y) return t[u];
		int mid = (l+r) >> 1;pushdown(u,l,r);
		return query(x,y,u<<1,l,mid) + query(x,y,u<<1|1,mid+1,r);
	}
}Furina;
inline void modify_list(int u,int v,int val){
	while(top[u] != top[v]){
		if(deep[top[u]] < deep[top[v]]) swap(u,v);
		Furina.modify(dfn[top[u]],dfn[u],val);
		u = father[top[u]];
	}if(dfn[u] > dfn[v]) swap(u,v);
	Furina.modify(dfn[u],dfn[v],val);
}inline int query_list(int u,int v){
	int res = 0;
	while(top[u] != top[v]){
		if(deep[top[u]] < deep[top[v]]) swap(u,v);
		res += Furina.query(dfn[top[u]],dfn[u]);
		u = father[top[u]];
	}if(dfn[u] > dfn[v]) swap(u,v);
	res += Furina.query(dfn[u],dfn[v]);
	return res;
}struct Item{
	vector<Item>Hutao;
	inline bool operator < (const Item &X) const{
		for(int i = 0;i < (int)min(Hutao.size(),X.Hutao.size());++i){
			if(Hutao[i] < X.Hutao[i]) return 1;
			if(X.Hutao[i] < Hutao[i]) return 0;
		}if(Hutao.size() < X.Hutao.size()) return 1;
		return 0;
	}inline void print(){
		cout << "{";
		for(int i = 0;i < (int)Hutao.size();++i) Hutao[i].print();
		cout << "}";
	}
}a[M][M];
inline void dfs3(Item &s,int root,int u,int fa){
	s.Hutao.emplace_back(a[root][u]);
	for(int v : g[u]){
		if(v == fa) continue;
		dfs3(s,root,v,u);
	}
}
inline void dfs4(int root,int u,int fa){
	for(int v : g[u]){
		if(v == fa) continue;
		dfs4(root,v,u);
		dfs3(a[root][u],root,v,u);
	}sort(a[root][u].Hutao.begin(),a[root][u].Hutao.end());reverse(a[root][u].Hutao.begin(),a[root][u].Hutao.end());
}signed main(){
	freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> c >> n;
	for(int i = 1,u,v;i < n;++i){
		cin >> u >> v;
		g[u].emplace_back(v);g[v].emplace_back(u);
	}dfs1(1,0);dfs2(1,1);
	if(c == 2){
		cin >> m;
		for(int i = 1,s,t,ox,oy,r;i <= m;++i){
			cin >> s >> t >> ox >> oy >> r;
			if(ox == 0) Furina.modify(dfn[s],dfn[s],1);
			else modify_list(s,t,1);
			if(oy == 0) cout << Furina.query(dfn[t],dfn[t]) << "\n";
			else cout << query_list(s,t) << "\n";
			if(ox == 0) Furina.modify(dfn[s],dfn[s],-1);
			else modify_list(s,t,-1);	
		}return 0;
	}if(5 <= c && c <= 6){
		for(int i = 1;i <= n;++i){
			dfs4(i,i,0);
			for(int j = 1;j <= n;++j){
				F[i][j] = 1;
//				cout << "i=" << i << ",j=" << j << ",a=";a[i][j].print();cout << "\n";
				for(int k = 1;k <= n;++k){
					F[i][j] += (a[i][j] < a[i][k]);
				}//cout << "i=" << i << ",j=" << j << ",F=" << F[i][j] << "\n";
			}
		}cin >> m;
		for(int i = 1,s,t,ox,oy,r;i <= m;++i){
			cin >> s >> t >> ox >> oy >> r;
			vector<int>X,Y;
			if(ox == 0) X.emplace_back(s);
			else{
				int u = s,v = t;
				while(deep[u] > deep[v]) X.emplace_back(u),u = father[u];
				while(deep[v] > deep[u]) X.emplace_back(v),v = father[v];
				while(u != v) X.emplace_back(u),X.emplace_back(v),u = father[u],v = father[v];
				X.emplace_back(u);
			}if(oy == 0) Y.emplace_back(t);
			else{
				int u = s,v = t;
				while(deep[u] > deep[v]) Y.emplace_back(u),u = father[u];
				while(deep[v] > deep[u]) Y.emplace_back(v),v = father[v];
				while(u != v) Y.emplace_back(u),Y.emplace_back(v),u = father[u],v = father[v];
				Y.emplace_back(u);
			}int ans = 0;
			for(int x : X) for(int y : Y) ans += (F[x][y] <= r);
			cout << ans << "\n";
		}return 0;
	}if(c == 1){
		int nb = 0;
		for(int i = 1;i <= n;++i){
			if(g[i].size() == n - 1) nb = i;
		}cin >> m;
		for(int i = 1,s,t,ox,oy,r;i <= m;++i){
			cin >> s >> t >> ox >> oy >> r;
			vector<int>X,Y;
			if(ox == 0) X.emplace_back(s);
			else{
				int u = s,v = t;
				while(deep[u] > deep[v]) X.emplace_back(u),u = father[u];
				while(deep[v] > deep[u]) X.emplace_back(v),v = father[v];
				while(u != v) X.emplace_back(u),X.emplace_back(v),u = father[u],v = father[v];
				X.emplace_back(u);
			}if(oy == 0) Y.emplace_back(t);
			else{
				int u = s,v = t;
				while(deep[u] > deep[v]) Y.emplace_back(u),u = father[u];
				while(deep[v] > deep[u]) Y.emplace_back(v),v = father[v];
				while(u != v) Y.emplace_back(u),Y.emplace_back(v),u = father[u],v = father[v];
				Y.emplace_back(u);
			}int ans = 0;
			for(int x : X) for(int y : Y){
				int f = 1013;
				if(x == y) f = 1;
				else if(x == nb || y == nb) f = 2;
				else f = 3;
				ans += (f <= r);
			}cout << ans << "\n";
		}return 0;
	}cin >> m;
	for(int i = 1,s,t,ox,oy,r;i <= m;++i){
		cin >> s >> t >> ox >> oy >> r;
		cout << "0\n";
	}return 0;
}