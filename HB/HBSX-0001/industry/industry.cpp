#include<bits/stdc++.h>
#define ull unsigned long long
using namespace std;

int Tid,n,x,y,Q,rt;
int mxdep[100010],ans[100010];
ull Hash[100010],base0=3071110,base1=235711131517;
vector<int> line[100010];
vector<int> son[100010];
mt19937 rnd(114514);
struct Qry{
	int s,t,ox,oy,r,id;
};
vector<Qry> q[100010];

namespace Sub1{
	int rt;
	int F(int x,int y){
		if(x==y) return 1;
		if(x==rt) return 2;
		if(y==rt) return 2;
		return 3;
	}
	int Solve(int s,int t,int ox,int oy,int r){
		if(s==t) return r>=1;
		vector<int> Sx,Sy;
		if(ox==0) Sx.push_back(s);
		else{
			if(s==rt||t==rt) Sx.push_back(s),Sx.push_back(t);
			else Sx.push_back(s),Sx.push_back(t),Sx.push_back(rt);
		}
		if(oy==0) Sy.push_back(t);
		else{
			if(s==rt||t==rt) Sy.push_back(s),Sy.push_back(t);
			else Sy.push_back(s),Sy.push_back(t),Sy.push_back(rt);
		}
		int ans=0;
		for(auto u:Sx){
			for(auto v:Sy){
				if(F(u,v)<=r) ++ans;
			}
		}
		return ans;
	}

	void solve(){
		cin>>n;
		for(int i=1;i<n;++i){
			cin>>x>>y;
			line[x].push_back(y);
			line[y].push_back(x);
		}

		for(int i=1;i<=n;++i){
			if((int)line[i].size()>1) rt=i;
		}
		cin>>Q;
		for(int i=1;i<=Q;++i){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<Solve(s,t,ox,oy,r)<<'\n';
		}
	}

}

namespace Sub2{
	int dfn[100010],st[20][100010],dep[100010],tot;
	int cmp(int x,int y) {return dfn[x]<dfn[y]?x:y;}
	void dfs(int x,int fa){
		dfn[x]=++tot,st[0][tot]=fa;
		for(auto v:line[x]){
			if(v==fa) continue;
			dep[v]=dep[x]+1;
			dfs(v,x);
		}
	}
	void Init(){
		for(int k=1;k<=__lg(n);++k){
			for(int i=1;i<=n;++i){
				st[k][i]=cmp(st[k-1][i],st[k-1][i+(1<<(k-1))]);
			}
		}
	}
	int LCA(int x,int y){
		if(x==y) return x;
		x=dfn[x],y=dfn[y];
		if(x>y) swap(x,y);
		int k=__lg(y-x);
		return cmp(st[k][x+1],st[k][y-(1<<k)+1]);
	}
	void solve(){
		cin>>n;
		for(int i=1;i<n;++i){
			cin>>x>>y;
			line[x].push_back(y);
			line[y].push_back(x);
		}
		dfs(1,0);
		Init();
		cin>>Q;
		for(int i=1;i<=Q;++i){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t) cout<<1<<'\n';
			else if(ox==0&&oy==0) cout<<0<<'\n';
			else if(ox==0||oy==0) cout<<1<<'\n';
			else cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<'\n';
		}
	}
}

bool cmp(int x,int y){
	int siz=min((int)son[x].size(),(int)son[y].size());
	if(mxdep[x]!=mxdep[y]) return mxdep[x]>mxdep[y];
	for(int i=0;i<siz;++i){
		int sx=son[x][i],sy=son[y][i];
		if(Hash[sx]==Hash[sy]) continue;
		return cmp(sx,sy);
	}
	return son[x].size()>son[y].size();
}
ull Xor_Shift(ull x){
	x^=base1;
	x^=(x<<7);
	x^=(x>>13);
	x^=(x<<17);
	x^=base1;
	return x;
}

void dfs1(int x,int fa){
	mxdep[x]=1,Hash[x]=base0;
	for(auto v:line[x]){
		if(v==fa) continue;
		dfs1(v,x);
		son[x].push_back(v);
		mxdep[x]=max(mxdep[x],mxdep[v]+1);
		Hash[x]+=(Xor_Shift(Hash[v]));
	}
	sort(son[x].begin(),son[x].end(),cmp);
	return;
}
void calc(int x){
	for(auto v:q[x]){
		int t=v.t,id=v.id;
		int cnt=1;
		if(v.r==1){
			if(x==t) ans[id]=1;
		}
		else if(v.r==2){
			ans[id]=1;
			for(auto u:son[x]){
				if(cmp(u,t)) {ans[id]=0;break;}
			}
		}
		else{
			for(int i=1;i<=n;++i){
				if(cmp(i,t)) ++cnt;
				if(cnt>v.r) break;
			}
			if(cnt<=v.r) ans[id]=1;
		}
	}
}
void change(int u,int v){
	mxdep[u]=mxdep[v]=1;
	Hash[u]=Hash[v]=base0;
	son[u].clear(),son[v].clear();
	for(auto x:line[u]){
		if(x==v) continue;
		son[u].push_back(x);
		mxdep[u]=max(mxdep[u],mxdep[x]+1);
		Hash[u]+=(Xor_Shift(Hash[x]));
	}
	sort(son[u].begin(),son[u].end(),cmp);

	for(auto x:line[v]){
		son[v].push_back(x);
		mxdep[v]=max(mxdep[u],mxdep[x]+1);
		Hash[v]+=(Xor_Shift(Hash[x]));
	}
	sort(son[v].begin(),son[v].end(),cmp);
	return;
}
void dfs2(int x,int fa){
	calc(x);
	for(auto v:line[x]){
		if(v==fa) continue;
		change(x,v);
		dfs2(v,x);
		change(v,x);
	}
	return;
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);

	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);

	cin>>Tid;
	if(Tid==1) {Sub1::solve();return 0;}
	if(Tid==2) {Sub2::solve();return 0;}

	cin>>n;
	for(int i=1;i<n;++i){
		cin>>x>>y;
		line[x].push_back(y);
		line[y].push_back(x);
	}
	
	cin>>Q;
	for(int i=1;i<=Q;++i){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		q[s].push_back((Qry){s,t,ox,oy,r,i});
	}
	dfs1(1,0);
	dfs2(1,0);
	for(int i=1;i<=Q;++i){
		cout<<ans[i]<<'\n';
	}

	return 0;
}