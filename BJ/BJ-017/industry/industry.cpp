#include<bits/stdc++.h>
using namespace std;
#define ull unsigned long long
#define pii pair<int,int >
#define fir first
#define sec second
#define mk make_pair
const int INF = 1e9 + 7,MX = 1e5 + 7;
ull G(ull x){
	return x * x * x * 233 + x * 1145 + 1919810;
}
vector<int > g[MX];
int dfn[MX],sz[MX],ht[MX],dep[MX],tot = 0;
ull geths(pii x){return (ull)(x.fir) * 1000000000ull + x.sec;}
pii breakhs(ull x){
	pii ret;ret.fir = x / 1000000000ull;ret.sec = x % 1000000000ull;
	return ret;
}
unordered_map<ull,int > subrk,subht;
unordered_map<ull,ull > subfsh;
unordered_map<ull,vector<pii > > subs;
vector<pii > subtr[MX];ull fsh[MX];int fa[MX];
void dfs1(int x,int f){
	ull hsh = 1;sz[x] = 1;dfn[x] = ++tot;
	fa[x] = f;dep[x] = dep[f] + 1;
	for(auto it : g[x]){
		if(it == f)continue;
		dfs1(it,x);ht[x] = max(ht[x],ht[it] + 1);
		hsh = hsh + G(fsh[it]);sz[x] += sz[it];
	}
	subtr[ht[x]].push_back(mk(f,x));
	subht[geths(mk(f,x))] = ht[x];
	subfsh[geths(mk(f,x))] = hsh;
	fsh[x] = hsh;
}
void dfs2(int x,int f,ull ouths,int outht){
	ull sum = 1;
	if(x != f){
		subtr[outht].push_back(mk(x,f));
		subht[geths(mk(x,f))] = outht;
		subfsh[geths(mk(x,f))] = ouths;
		sum += G(ouths);
	}
	int mxht = outht + 1,secht = -INF,pos = f;
	for(auto it : g[x]){
		if(it == f)continue;
		sum += G(fsh[it]);
		if(ht[it] + 1 >= mxht){secht = mxht;mxht = ht[it] + 1;pos = it;}
		else if(ht[it] + 1 >= secht)secht = ht[it] + 1;
	}
	if(x != f){
		subtr[mxht].push_back(mk(x,x));
		subht[geths(mk(x,x))] = mxht;
		subfsh[geths(mk(x,x))] = sum;
	}
	for(auto it : g[x]){
		if(it == f)continue;
		if(it == pos)dfs2(it,x,sum - G(fsh[it]),secht);
		else dfs2(it,x,sum - G(fsh[it]),mxht);
	}
}
void buildsubs(pii x){
	ull hs = geths(x);
	if(subs.find(hs) == subs.end()){
		vector<pii > ch;
		for(auto it : g[x.sec]){
			if(it != x.fir)ch.push_back(mk(x.sec,it));
		}
		sort(ch.begin(),ch.end(),[&](pii a,pii b){
				ull aa = geths(a),bb = geths(b);
				int hta = subht[aa],htb = subht[bb];
				return hta != htb ? hta > htb : subrk[aa] < subrk[bb];
			});
		subs[hs] = ch;
	}
}
bool cmp(pii x,pii y){
	ull hsx = geths(x),hsy = geths(y);
	if(hsx == hsy)return false;
	if(subfsh[hsx] == subfsh[hsy])return false;
	buildsubs(x);buildsubs(y);
	vector<pii > xx = subs[hsx],yy = subs[hsy];
	for(int i = 0;i < yy.size();i++){
		if(i >= xx.size())return false;
		pii a = xx[i],b = yy[i];
		ull hsa = geths(a),hsb = geths(b);
		int hta = subht[hsa],htb = subht[hsb];
		if(hta != htb)return hta > htb;
		else if(subrk[hsa] != subrk[hsb])return subrk[hsa] < subrk[hsb];
	}
	if(xx.size() != yy.size())return true;
	else {cerr << "WA!\n";exit(0);}
}
struct query{
	int s,t,r,ti;
};
vector<query > qu[MX];
int ans[MX];
int lowbit(int x){return x & -x;}
struct bit{
	vector<int > s;int len;
	void init(int N){len = N;s.resize(N + 1);}
	void modify(int x,int v){
		for(int i = x;i <= len;i += lowbit(i))s[i] += v;
	}
	int query(int x){
		int ret = 0;
		for(int i = x;i >= 1;i -= lowbit(i))ret += s[i];
		return ret;
	}
}bits[MX];
bit all;
vector<pii > add[MX],del[MX];

int cid1calc(int s,int t,int rt){
	if(s == rt){
		if(t == rt)return 1;
		else return 2;
	}
	else{
		if(s == t)return 1;
		else if(t == rt)return 2;
		else return 3;
	}
}

vector<int > getpath(int x,int y){
	vector<int > ret;
	while(x != y){
		if(dep[x] > dep[y]){ret.push_back(x);x = fa[x];}
		else {ret.push_back(y);y = fa[y];}
	}
	ret.push_back(x);
	return ret;
}

int buc[MX];

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios :: sync_with_stdio(false);
	int cid;cin >> cid;
	int n;cin >> n;
	for(int i = 1;i < n;i++){int u,v;cin >> u >> v;g[u].push_back(v);g[v].push_back(u);}
	
	int rt = 1;
	int m;cin >> m;
	if(cid == 1){
		for(int i = 1;i <= n;i++)if(g[i].size() == n - 1)rt = i;
		for(int Case = 1;Case <= m;Case++){
			int s,t,ox,oy,r;
			cin >> s >> t >> ox >> oy >> r;
			vector<int > tmps,tmpt;
			if(ox == 0)tmps.push_back(s);
			else{
				if(s == rt && t == rt)tmps.push_back(s);
				else if(s == rt){tmps.push_back(rt);tmps.push_back(t);}
				else if(t == rt){tmps.push_back(s);tmps.push_back(rt);}
				else{tmps.push_back(s);tmps.push_back(rt);tmps.push_back(t);}
			}
			if(oy == 0)tmpt.push_back(t);
			else{
				if(s == rt && t == rt)tmpt.push_back(s);
				else if(s == rt){tmpt.push_back(rt);tmpt.push_back(t);}
				else if(t == rt){tmpt.push_back(s);tmpt.push_back(rt);}
				else{tmpt.push_back(s);tmpt.push_back(rt);tmpt.push_back(t);}
			}
			int res = 0;
			for(auto x : tmps)for(auto y : tmpt)if(cid1calc(x,y,rt) <= r)res++;
			cout << res << '\n';
		}
		return 0;
	}
	else if(cid == 2){
		dfs1(rt,rt);
		for(int Case = 1;Case <= m;Case++){
			int s,t,ox,oy,r;
			cin >> s >> t >> ox >> oy >> r;
			vector<int > tmps,tmpt;
			if(ox == 0)tmps.push_back(s);
			else{tmps = getpath(s,t);}
			if(oy == 0)tmpt.push_back(t);
			else{tmpt = getpath(s,t);}
			int res = 0;
			for(auto x : tmps)buc[x]++;
			for(auto y : tmpt)res += buc[y];
			for(auto x : tmps)buc[x]--;
			cout << res << '\n';
		}
		return 0;
	}
	else{
		dfs1(rt,rt);dfs2(rt,rt,0,-1);
		for(int i = 0;i < n;i++){
			if(i == 0){
				for(auto it : subtr[i])	subrk[geths(it)] = 1;
				bits[i].init(1);
			}
			else if(!subtr[i].empty()){
				sort(subtr[i].begin(),subtr[i].end(),cmp);
				int cnt = 0;ull lashs = 0;
				
				for(auto it : subtr[i]){
					ull curhs = geths(it);
					if(cnt == 0 || subfsh[curhs] != subfsh[lashs])subrk[curhs] = ++cnt;
					else subrk[curhs] = cnt;
					lashs = curhs;
				}
				bits[i].init(cnt);
			}
			for(auto it : subtr[i]){
				ull curhs = geths(it);
			}
		}
		
		for(int Case = 1;Case <= m;Case++){
			int s,t,ox,oy,r;
			cin >> s >> t >> ox >> oy >> r;
			qu[dfn[s]].push_back((query){s,t,r,Case});
		}
		for(auto it : subht){
			pii tmp = breakhs(it.fir);
			if(tmp.fir == tmp.sec){add[dfn[tmp.fir]].push_back(tmp);del[dfn[tmp.fir] + 1].push_back(tmp);}
			else if(dfn[tmp.fir] < dfn[tmp.sec]){add[1].push_back(tmp);del[dfn[tmp.sec]].push_back(tmp);add[dfn[tmp.sec] + sz[tmp.sec]].push_back(tmp);}
			else {add[dfn[tmp.fir]].push_back(tmp);del[dfn[tmp.fir] + sz[tmp.fir]].push_back(tmp);}
		}
		all.init(n + 1);
		for(int i = 1;i <= n;i++){
			for(auto it : add[i]){
				ull hs = geths(it);int ht = subht[hs],rk = subrk[hs];
				all.modify(ht + 1,1);bits[ht].modify(rk,1);
			}
			for(auto it : del[i]){
				ull hs = geths(it);int ht = subht[hs],rk = subrk[hs];
				all.modify(ht + 1,-1);bits[ht].modify(rk,-1);
			}
			for(auto it : qu[i]){
				int s = it.s,t = it.t,r = it.r,ti = it.ti;
				pii sub = mk(fa[t],t);
				for(auto jt : g[t]){
					if(jt != fa[t] && dfn[jt] <= dfn[s] && dfn[s] <= dfn[jt] + sz[jt] - 1){
						sub = mk(jt,t);break;
					}
				}
				ull hs = geths(sub);int ht = subht[hs],myrk = subrk[hs];
				int rk = 1;rk += all.query(n + 1) - all.query(ht + 1);rk += bits[ht].query(myrk - 1);
				if(rk <= r)ans[ti] = 1;
				else ans[ti] = 0;
			}
		}
		for(int i = 1;i <= m;i++)cout << ans[i] << '\n';
		return 0;
	}
}