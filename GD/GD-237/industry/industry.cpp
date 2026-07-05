#include<bits/stdc++.h>
#define mem(a) memset(a,0,sizeof(a))

using namespace std;

const int N=2e5+5;

long long cc,n,m,u[N],v[N],x;
vector<int> e[N];

int ask(int p,int q,int r){
	if(n==2&&p!=x) p=3-p,q=3-q;
	if(p==x){
		if(q!=x) return r>=2;
		return 1;
	}
	if(p==q) return 1;
	if(q==x) return r>=2;
	return r>=3;
}

int f[N][25],dep[N];

void dfs1(int o,int fa){
	dep[o]=dep[fa]+1;
	f[o][0]=fa;
	for(int i=1;i<=20;i++) f[o][i]=f[f[o][i-1]][i-1];
	for(auto u:e[o]){
		if(u==fa) continue;
		dfs1(u,o);
	}
}

priority_queue<pair<int,int>> p;
int rk[N],ff[N],id[N],son[N][2],siz[N],b[N],fa[N],xdd,rt,c[N];
vector<int> s[N];

int askrk(int o){
	o=id[o];
//	cout<<"wwwwwwwwwwwwwwwwwwwwwwww\n";
	int res=1+siz[son[o][0]];
	while(o){
		int d=fa[o];
		if(son[d][1]==o) res+=c[d]+siz[son[d][0]];
		o=d;
//		cout<<res<<"hhhh\n";
	}
	return res;
}

void pushup(int p){
	fa[son[p][0]]=p;
	fa[son[p][1]]=p;
	siz[p]=siz[son[p][0]]+siz[son[p][1]]+c[p];
}

void split(int p,int k,int &x,int &y){
	if(!p){
		x=y=0;
		return;
	}
	if(siz[son[p][0]]+1<=k){
		x=p;
		split(son[p][1],k-(siz[son[p][0]]+1),son[p][1],y);
	}
	else{
		y=p;
		split(son[p][0],k,x,son[p][0]);
	}
	pushup(p);
}

int merge(int x,int y){
	if(!x||!y) return x|y;
	if(b[x]<b[y]){
		son[x][1]=merge(son[x][1],y);
		pushup(x);
		return x;
	}
	else{
		son[y][0]=merge(x,son[y][0]);
		pushup(y);
		return y;
	}
}

void out(int p){
	if(!p) return;
	out(son[p][0]);
	cout<<p<<" ";
	out(son[p][1]); 
}

bool cmp(int a,int b){
	return askrk(a)>askrk(b);
}

int comp(int a,int b){//a==b:0   a<b:1   a>b:2
	int f=min(s[a].size(),s[b].size());
	int p=s[a].size(),q=s[b].size();
	for(int i=0;i<f;i++) if(askrk(s[a][i])!=askrk(s[b][i])) return 1+(askrk(s[a][i])>askrk(s[b][i]));
	if(p!=q) return 1+(p>q);
	return 0;
}

int find(int p,int o){
	if(!p) return 0;
	int h=comp(p,o);
	if(h==0){
		id[o]=p;
		c[p]++;
		siz[p]++;
		return -1e9;
	}
	int res;
//	cout<<h<<"jjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjj\n";
	if(h==1) res=find(son[p][1],o)+siz[son[p][0]]+c[p];
	else res=find(son[p][0],o);
//	cout<<res<<"wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww\n";
	pushup(p);
	return res;
}

void dfs2(int o,int fa){
	ff[o]=fa;
	siz[o]=1;
	for(auto u:e[o]){
		if(u==fa) continue;
		dfs2(u,o);
		siz[o]+=siz[u];
	}
	p.push({-siz[o],2*o+1});
	for(auto u:e[o]) if(u!=fa) s[2*o+1].push_back(2*u+1);
	if(o!=1){
		p.push({siz[o]-n,2*o});
		for(auto u:e[fa]) if(u!=o&&u!=ff[fa]) s[2*o].push_back(2*u+1);
		if(fa!=1) s[2*o].push_back(2*fa);
	}
}

int lca(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=20;i>=0;i--) if(dep[f[u][i]]>=dep[v]) u=f[u][i];
	if(u==v) return u;
	for(int i=20;i>=0;i--) if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
	return f[u][0];
}

mt19937 rnd(5324791);

vector<int> d;

void dfs3(int o){
	cout<<o<<"\n";
	for(auto u:s[o]) dfs3(u);
	d.push_back(o);
}

//int dfs4(int o,int fa,bool s){
//	for(auto u:e[o]) 
//}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>cc>>n;
	for(int i=1;i<n;i++) cin>>u[i]>>v[i];
	for(int i=1;i<n;i++) e[u[i]].push_back(v[i]),e[v[i]].push_back(u[i]);
	cin>>m;
	if(cc==1){
		if(n==2) x=u[1];
		else {
			if(u[1]==u[2]||u[1]==v[2]) x=u[1];
			else x=u[2]; 
		}
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			int ans=0;
			vector<int> p,q;
			if(ox==0) p.push_back(s);
			else{
				if(s==t) p.push_back(s);
				else if((s==x)!=(t==x)) p.push_back(s),p.push_back(t);
				else p.push_back(s),p.push_back(t),p.push_back(x);
			}
			if(oy==0) q.push_back(t);
			else{
				if(s==t) q.push_back(t);
				else if((s==x)!=(t==x)) q.push_back(s),q.push_back(t);
				else q.push_back(s),q.push_back(t),q.push_back(x);
			}
			for(auto u:p) for(auto v:q) ans+=ask(u,v,r);
			cout<<ans<<"\n";
		}
	}
	if(cc==2){
		dfs1(1,0);
		while(m--){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t) ans=1;
			else if(ox==1&&oy==1) ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
			else if(ox||oy) ans=1;
			cout<<ans<<"\n";
		}
	}
	return 0;
	if(cc<=8){
		dfs2(1,0);
//		for(int i=1;i<=n;i++){
//			cout<<i<<"\n";
//			for(auto u:s[2*i+1]) cout<<u<<" ";
//			cout<<"\n";
//			for(auto u:s[2*i]) cout<<u<<" ";
//			cout<<"\n-----\n";
//		}
		while(!p.empty()){
			int o=p.top().second;
//			cout<<p.top().first<<"hhhh\n";
			p.pop();
			sort(s[o].begin(),s[o].end(),cmp);
			int k=find(rt,o);
			if(k>=0){
//				cout<<k<<"ggggggggggggggggggg\n";
				int x,y,z;
				split(rt,k,x,z);
				y=o;
				b[y]=rnd();
				siz[y]=1;
				id[o]=o;
				c[y]=1;
				rt=merge(x,y);
				rt=merge(rt,z);
			}
//			cout<<comp(6,7)<<"qqqq\n";
//			cout<<o<<"ffff\n";
//			out(rt);
//			cout<<"\n-----------\n";
		}
//		cout<<fa[7]<<"wwww\n";
//		cout<<son[6][1]<<"ggg\n";
		for(int i=2;i<=2*n+1;i++) rk[i]=askrk(i);
//		for(int i=1;i<=n;i++) cout<<id[2*i]<<" "<<id[2*i+1]<<"\n";
//		cout<<"------\n";
//		for(int i=1;i<=n;i++) cout<<rk[2*i]<<" "<<rk[2*i+1]<<"\n";
		if(n<=2000&&m<=2000){
			while(m--){
				d.clear();
				int s,t,ox,oy,r;
				cin>>s>>t>>ox>>oy>>r;
				if(s==t){
					cout<<"1\n";
					continue;
				}
				for(auto u:e[s]){
					if(u==ff[s]) dfs3(2*s);//,cout<<2*s<<"fff\n";
					else dfs3(2*u+1);//,cout<<2*u+1<<"lllll\n";
				}
//				cout<<"\n";
//				int f=dfs4(s,0);
////				for(auto u:d) if(u/2==t) f=u;
////				cout<<f<<"vvvvvvv\n";
//				int h=2;
//				for(auto u:d) if(rk[u]>rk[f]) h++;
////				cout<<h<<"dddd\n";
//				cout<<(h<=r)<<"\n";
			}
		}
		else{
			while(m--){
				d.clear();
				int s,t,ox,oy,r;
				cin>>s>>t>>ox>>oy>>r;
				if(s==t){
					cout<<"1\n";
					continue;
				}
				for(auto u:e[s]){
					if(u==ff[s]) d.push_back(2*s);
					else d.push_back(2*u+1);
				}
				int f=0;
				for(auto u:d) if(u/2==t) f=u;
				if(!f){
					cout<<"0\n";
					continue;
				}
				int h=2;
				for(auto u:d) if(rk[u]>rk[f]) h++;
				cout<<(h<=r)<<"\n";
			}
		}
	}
}



