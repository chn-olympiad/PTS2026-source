#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define pb emplace_back
int cid;
inline ll read(){ ll x; scanf("%lld",&x); return x;}

int n,m;
vector<int>E[100005];

int s,t,ox,oy,r;
int dfn[100005], out[100005], seq[100005], mxd[100005], tim;

void dfs(int x,int fa){
	dfn[x]=(++tim); seq[tim]=x;
	mxd[x] = 1;
	for(auto y: E[x]){
		if(y==fa) continue;
		dfs(y,x);
		mxd[x] = max(mxd[y]+1, mxd[x]);
	}
	out[x]=tim;
}

int rt;
int calc1(int x,int y,int r){
	if(x==rt){
		if(y==rt) return r>=1;
		else return r>=2;
	}else{
		if(y==x) return r>=1;
		else if(y==rt) return r>=2;
		else return r>=3;
	}
}
void solve1(){
	rt=0;
	for(int i=1;i<=n;i++){
		if(E[i].size() > E[rt].size()) rt = i;
	} 
	// cerr<<"rt="<<rt<<endl

	m = read();

	int tot=0;
	for(int ss=1;ss<=m;ss++){
		s=read(),t=read(),ox=read(),oy=read(),r=read();

		// if(ss==1) cerr<<"ox = "<<ox<<" oy = "<<oy<<endl;
				
		vector<int>ch, va, vb;
		if(s==rt || t==rt){
			ch.pb(s);
			if(s!=t) ch.pb(t);
		}else{
			if(s==t) ch.pb(s);
			else ch.pb(s),ch.pb(rt),ch.pb(t);
		}

		tot = 0;

		if(ox==0) va = {s}; else va = ch;
		if(oy==0) vb = {t}; else vb = ch;

		for(int a: va)
			for(int b: vb){
				// if(ss==1) cerr<<a<<" "<<b<<" "<<r<<endl;
				tot += calc1(a,b,r);
			}

		printf("%d\n", tot);
	}
}

void solve2(){

}

int mp[2005][2005];

bool st[2005];

vector<int>g[2005];

vector<int>res;
int rk[2005][2005];

int PY = 0;
int cmp(int x,int y){
	if(mxd[x] != mxd[y]){
		return mxd[x] < mxd[y] ? -1 : 1;
	}

	if(mp[x][y]>=PY-1) return mp[x][y]-PY;
	if(mp[y][x]>=PY-1) return -(mp[y][x]-PY);

	assert(g[x].size() && g[y].size());

	int fx = (st[x] ? g[x][0] : *max_element(g[x].begin(), g[x].end(), [](int a,int b){ return cmp(a,b) == 1; }));
	int fy = (st[y] ? g[y][0] : *max_element(g[y].begin(), g[y].end(), [](int a,int b){ return cmp(a,b) == 1; }));

	int now = cmp(fx, fy);
	if(now) return mp[x][y] = now;
	
	if(!st[x]) st[x]=1, stable_sort(g[x].begin(), g[x].end(), [](int a,int b){ return cmp(a,b) == 1; });
	if(!st[y]) st[y]=1, stable_sort(g[y].begin(), g[y].end(), [](int a,int b){ return cmp(a,b) == 1; });

	for(int i=0; i<min(g[x].size(), g[y].size()); i++){
		int now = cmp(g[x][i], g[y][i]);
		if(now!=0){
			mp[x][y] = now + PY;
			return now;
		}
	}
	int ret;
	if(g[x].size()<g[y].size()) ret=-1;
	else if(g[x].size()==g[y].size()) ret=0;
	else ret=1;

	mp[x][y] = ret + PY;
	return mp[x][y] = ret;
}
void brute(){
	for(int x=1;x<=n;x++){
		PY += 3;
		// cerr<<"x="<<x<<endl;

		tim=0;
		dfs(x,0);
		memset(mp,0,sizeof(mp));

		memset(st,0,sizeof(st));

		for(int a=1;a<=n;a++){
			g[a].clear();
			for(int b=dfn[a]+1;b<=out[a];b++) g[a].pb(seq[b]);
		}

		vector<int>res;
		for(int i=1;i<=n;i++) res.pb(i);

		stable_sort(res.begin(), res.end(), [](int x,int y){ return cmp(x,y)==1; });

		for(int i=0; i<n; i++){
			rk[x][res[i]] = i+1;
			if(i && cmp(res[i-1], res[i]) == 0) rk[x][res[i]] = rk[x][res[i-1]];
		}
	}
	m=read();
	while(m--){
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		printf("%d\n", rk[s][t] <= r);
	}
}
void procedure(){
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		E[u].pb(v), E[v].pb(u);
	}

	if(cid==1){
		solve1();
	}else if(cid==2){
		solve2();
	}else brute();
}
int main(){
	assert(freopen("industry.in","r",stdin));
	assert(freopen("industry.out","w",stdout));
	cid=read(); int T=1;
	while(T--) procedure();
}