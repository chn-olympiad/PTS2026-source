#include <bits/stdc++.h>
#define pb push_back
using namespace std;
bool ST;

int read(){
	char ch = getchar();int f = 1,s = 0;
	for (;ch < '0' || ch > '9';ch = getchar()) if (ch == '-') f = -1;
	for (;'0' <= ch && ch <= '9';ch = getchar()) s = (s << 3) + (s << 1) + ch - '0';
	return s * f; 
}

const int N = 1e5 + 5;

int C,n,m,frt,dep[N],faa[N][20];
vector<int> G[N];

void dfsC2(int u,int fa){
	faa[u][0] = fa,dep[u] = dep[fa] + 1;
	for (auto v : G[u]) if (v != fa) dfsC2(v,u);
}

int LCA(int x,int y){
	if (dep[x] < dep[y]) swap(x,y);
	for (int i = 16;i >= 0;--i) if (dep[faa[x][i]] >= dep[y]) x = faa[x][i];
	if (x == y) return x;
	for (int i = 16;i >= 0;--i) if (faa[x][i] != faa[y][i]) x = faa[x][i],y = faa[y][i];
	return faa[x][0]; 
} 

int getdis(int s,int t){return dep[s] + dep[t] - 2 * dep[LCA(s,t)] + 1;}

bool ED;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout); 
	ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	
	cin >> C >> n;
	for (int i = 1,u,v;i < n;++i){
		cin >> u >> v;
		G[u].pb(v);
		G[v].pb(u);
	}if (C == 1){
		cin >> m;frt = 1;
		if (G[1].size() == 1) frt = G[1][0];
		for (int i = 1,x,y,o1,o2,r;i <= m;++i){
			cin >> x >> y >> o1 >> o2 >> r;
			if (!o1 && !o2){
				if (x == y) cout << 1 << '\n';
				else if (x != frt && y != frt) cout << (int)(r >= 3) << '\n';
				else  cout << (int)(r >= 2) << '\n';
			}else if (!o1){
				if (x == y) cout << 1 << '\n';
				else if (x == frt) cout << 1 + (int)(r >= 2) << '\n';
				else{
					if (y == frt) cout << 1 + (int)(r >= 2) << '\n';
					else cout << 1 + (int)(r >= 2) + (int) (r >= 3) << '\n'; 
				}
			}else if (!o2){
				if (x == y) cout << 1 << '\n';
				else if (y == frt) cout << 1 + (int)(r >= 2) << '\n';
				else{
					if (x == frt) cout << 1 + (int)(r >= 2) << '\n';
					else cout << 1 + (int)(r >= 2) + (int) (r >= 3) << '\n'; 
				}
			}else{
				int p[5],len = 0,tot = 0;
				if (x == y) len = 1,p[1] = x;
				else if (x != frt && y != frt) len = 3,p[1] = x,p[2] = frt,p[3] = y;
				else if (x != frt) len = 2,p[1] = x,p[2] = frt;
				else len = 2,p[1] = y,p[2] = frt;
				for (int i = 1;i <= len;++i){
					for (int j = 1;j <= len;++j){
						if (p[i] == p[j]) ++tot;
						else if (p[i] != frt && p[j] != frt) tot += (int)(r >= 3);
						else tot += (int)(r >= 2);
					}
				}cout << tot << '\n';
			}
		}return 0;
	}if (C == 2){
		cin >> m;
		dfsC2(1,0);
		for (int j = 1;j <= 16;++j){
			for (int i = 1;i <= n;++i) faa[i][j] = faa[faa[i][j - 1]][j - 1];
		}for (int i = 1,x,y,o1,o2,r;i <= m;++i){
			cin >> x >> y >> o1 >> o2 >> r;
			if (!o1 && !o2) cout << (int)(x == y) << '\n';
			else if (!o1 || !o2) cout << 1 << '\n';
			else cout << getdis(x,y) << '\n';
		}return 0;
	}
	
//	cerr << "\ntime used: " << 1.0 * clock() / CLOCKS_PER_SEC * 1000.0 << " ms";
//	cerr << "memory used: " << 1.0 * abs(&ST - &ED) / 1024.0 / 1024.0 << " MB";
	return 0;
}
