#include<bits/stdc++.h>

using namespace std;



ifstream fin("industry.in");

ofstream fout("industry.out");

#define cin fin

#define cout fout



const int N=1e5+5;



int sid,n;

vector<int> E[N];



namespace Bao{



	const int N=20;

	

int rt,dep[N][N],fa[N][N];



 



void dfs1(int s,int u,int f){

	fa[s][u]=f;

	dep[s][u]=dep[s][f]+1;

	for(int v:E[u]) if(v!=f) dfs1(s,v,u);

}



int use[N][N][N],op[N][N][N];



int oper(int,int);



bool cmp(int x,int y){

	return oper(x,y)==1;

}



int oper(int y,int z){

	// cerr<<y<<" "<<z<<"\n";

	if(use[rt][y][z]) return op[rt][y][z];

	use[rt][y][z]=1;

	vector<int> A,B;

	for(int v:E[y]) if(v!=fa[rt][y]) A.push_back(v);

	for(int v:E[z]) if(v!=fa[rt][z]) B.push_back(v);

	sort(A.begin(),A.end(),cmp);

	sort(B.begin(),B.end(),cmp);

	int res;

	for(int i=0;i<min(A.size(),B.size());++i){

		res=oper(A[i],B[i]);

		if(res)

			return op[rt][y][z]=res;

	}

	if(A.size()>B.size()) return op[rt][y][z]=1;

	if(A.size()<B.size()) return op[rt][y][z]=-1;

	return op[rt][y][z]=0;

}



vector<int> path;



void Gp(int x,int y){

	path.clear();

	while(dep[1][x]>dep[1][y])

		path.push_back(x),x=fa[1][x];

	while(dep[1][y]>dep[1][x])

		path.push_back(y),y=fa[1][y];

	while(x!=y)

		path.push_back(x),path.push_back(y),y=fa[1][y],x=fa[1][x];

	path.push_back(x);

}



int f(int u,int v){

	int res=1;

	rt=u;

	for(int z=1;z<=n;++z) res+=(oper(z,v)==1);

	return res;

}



	void main(){

		for(int i=1;i<=n;++i) dfs1(i,i,0);

		// for(int i=1;i<=n;++i){

		// 	cerr<<"when rt is "<<i<<"\n";

		// 	rt=i;

		// 	for(int j=1;j<=n;++j){

		// 		for(int k=j+1;k<=n;++k){

		// 			cerr<<"a("<<j<<","<<k<<")="<<oper(j,k)<<"\n";

		// 		}

		// 	}

		// }

		int m; cin>>m;

		for(int qid=1;qid<=m;++qid){

			int s,t,ox,oy,r;

			cin>>s>>t>>ox>>oy>>r;

			Gp(s,t);

			vector<int> S,T;

			if(ox==0) S={s};

			else S=path;

			if(oy==0) T={t};

			else T=path;

			int ans=0;

			for(int u:S) for(int v:T) ans+=(f(u,v)<=r); 

			cout<<ans<<"\n";

		}	

		exit(0);

	}



}



int dep[N],fa[N];

void dfs(int u,int f){

	dep[u]=dep[f]+1;

	fa[u]=f;

	for(int v:E[u]) if(v!=f) dfs(v,u);

}



using i64=long long;



namespace A{

	vector<int> path;

	void Gp(int x,int y){

		path.clear();

		while(dep[x]>dep[y])

			path.push_back(x),x=fa[x];

		while(dep[y]>dep[x])

			path.push_back(y),y=fa[y];

		while(x!=y)

			path.push_back(x),path.push_back(y),y=fa[y],x=fa[x];

		path.push_back(x);

	}

	int f(int x,int y){

		if(E[x].size()==n-1){

			if(y==x) return 1;

			else return 2;

		} else {

			if(y==x) return 1;

			else if(E[y].size()==n-1) return 2;

			else return 3;

		}

	}

	void main(){

		int m; cin>>m;

		for(int i=1;i<=m;++i){

			int s,t,ox,oy,r;

			cin>>s>>t>>ox>>oy>>r;

			Gp(s,t);

			vector<int> S,T;

			if(ox==0) S={s};

			else S=path;

			if(oy==0) T={t};

			else T=path;

			int ans=0;

			for(int u:S) for(int v:T) ans+=(f(u,v)<=r); 

			cout<<ans<<"\n";

		}

		exit(0);

	}

}



signed main(){

	cin>>sid>>n;

	for(int i=1;i<n;++i){

		int u,v; cin>>u>>v;

		E[u].push_back(v);

		E[v].push_back(u);

	}

	dfs(1,0);

	if(sid==1) A::main();

	Bao::main();

	return 0;

}

