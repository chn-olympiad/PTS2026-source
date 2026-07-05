#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,u[N],v[N];
vector<int> g[N];
int m,s[N],t[N],ox[N],oy[N],r[N];
int fa[N],dep[N];

struct mset{
	vector<mset> el;
	mset() = default;
	mset(vector<mset>v):el(v){
		sort(el.begin(),el.end());
		reverse(el.begin(),el.end());
	}
};
map<int,mset> a[N];

const mset es;

bool operator ==(const mset &a,const mset &b){
	return a.el == b.el;
}

bool operator < (const mset &a,const mset &b){
	return a.el < b.el;
}

pair<set<int>,set<int>> XY(int s,int t,int ox,int oy){
	set<int> X={s},Y={t},path;
	while(dep[s]>dep[t]){
		path.insert(s);
		s=fa[s];
	}
	while(dep[t]>dep[s]){
		path.insert(t);
		t=fa[t];
	}
	while(s!=t){
		path.insert(s);
		path.insert(t);
		s=fa[s],t=fa[t];
	}
	path.insert(s);
	if(ox==1) X=path;
	if(oy==1) Y=path;
	return make_pair(X,Y);
}

void getA(int x,int u,int f){
	for(int v:g[u]){
		if(v==f) continue;
		getA(x,v,u);
		a[x][u].el.insert(a[x][v]);
	}
}

int f(int x,int y){
	int ret=1;
	a[x].clear();
	getA(x,x,x);
	for(int z=1;z<=n;z++){
		if(a[x][z]>a[x][y]){
			ret++;
		}
	}
	return ret;
}

void S0(){
	for(int i=1;i<=m;i++){
		auto tmp=XY(s[i],t[i],ox[i],oy[i]);
		auto &X=tmp.first;
		auto &Y=tmp.second;
		int cnt=0;
		for(int x:X){
			for(int y:Y){
				if(f(x,y)<=r[i]){
					cnt++;
				}
			}
		}
		cout<<cnt<<"\n";
	}
}

void S1(){
	int root=u[1];
	if(u[2]!=root&&v[2]!=root){
		root=u[2];
	}
	for(int i=1;i<=m;i++){
		if(s[i]==root&&t[i]==root){
			cout<<(1<=r[i])<<"\n";
		}else if(s[i]!=root&&t[i]!=root){
			if(ox[i]==0&&oy[i]==0){
				
			}
		}else{
			
		}
	}
}

void testMset(){
	return;
	mset a=es;
	mset b=es;
	mset c({es,es});
	cout<<(a<c)<<" "<<(c<mset({es,c}));
	exit(0);
}

void dfs0(int u){
	for(int v:g[u]){
		if(v==fa[u]) continue;
		dep[v]=dep[u]+1;
		fa[v]=u;
		dfs0(v);
	}
}

int main(){
	testMset();
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u[i]>>v[i];
		g[u[i]].push_back(v[i]);
		g[v[i]].push_back(u[i]);
	}
	fa[1]=0;
	dep[1]=1;
	dfs0(1);
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
	}
	S0();
	return 0;
}
