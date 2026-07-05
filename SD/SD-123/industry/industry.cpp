#include<bits/stdc++.h>
using namespace std;
int read(){
	int res=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		res=(res<<1)+(res<<3)+(c^48);
		c=getchar();
	}
	return res;
}
void print(int x){
	if(x>9)print(x/10);
	putchar((x%10)^48);
}
const int N=1e5+666;
int cid,n,dep[N];
vector<int>G[N];
vector<array<int,3> >Q[N];
string f[N];
vector<string>F[N];
vector<string>vec;
int ans[N]; 
signed fat[20][N];
void DFS(int u,int fa){
	fat[0][u]=fa;
	dep[u]=dep[fa]+1;
	for(int i=1;i<=18;++i){
		fat[i][u]=fat[i-1][fat[i-1][u]];
	}
	for(int v:G[u]){
		if(v==fa)continue;
		DFS(v,u);
	}
}
void dfs(int u,int fa){
	for(int v:G[u]){
		if(v==fa)continue;
		dfs(v,u);
		F[u].push_back(f[v]);
	}
	sort(F[u].begin(),F[u].end(),greater<>());
	f[u]="2";
	for(auto &p:F[u]){
		f[u]+=p;
	}
	f[u]+='1';
	vec.push_back(f[u]);
}
int LCA(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	for(int i=18;i>=0;--i){
		if(dep[fat[i][u]]>=dep[v])u=fat[i][u];
	}
	if(u==v)return u;
	for(int i=18;i>=0;--i){
		if(fat[i][u]!=fat[i][v]){
			u=fat[i][u];
			v=fat[i][v];
		}
	}
	return fat[0][u];
}
int GET(int x,int y,int root){
	if(x==y)return 1;
	if(x==root||y==root)return 2;
	return 3;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cid=read();n=read();
	for(int i=1;i<n;++i){
		int u=read(),v=read();
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(cid==1){
		int root=1;
		for(int i=1;i<=n;++i){
			if(G[i].size()>=2)root=i;
		}
		int q=read();
		for(int i=1;i<=q;++i){
			int s=read(),t=read(),o1=read(),o2=read(),r=read();
			if(s==t){
				putchar('1');putchar('\n');
				continue;
			}
			//s!=t
			vector<int>A,B;
			A.push_back(s);
			if(o1==1){
				A.push_back(t);
				if(s!=root&&t!=root)A.push_back(root);
			}
			B.push_back(t);
			if(o2==1){
				B.push_back(s);
				if(s!=root&&t!=root)B.push_back(root);
			}
			int ress=0;
			for(int x:A){
				for(int y:B){
					if(GET(x,y,root)<=r)ress++;
				}
			}
			print(ress);putchar('\n');
			continue;
		}
		return 0;
	}
	if(cid==2){
		DFS(1,1);
		int q=read();
		for(int i=1;i<=q;++i){
			int s=read(),t=read(),o1=read(),o2=read(),r=read();
			if(o1==0&&o2==0){
				if(s==t)putchar('1');
				else putchar('0');
				putchar('\n');
				continue;
			}
			if(o1!=o2){
				putchar('1');putchar('\n');
				continue;
			}
			int lca=LCA(s,t);
//			cerr<<dep[s]<<","<<dep[t]<<","<<dep[lca]<<"\n";
			if(lca==s||lca==t){
				print(max(dep[s],dep[t])-min(dep[s],dep[t])+1);
				putchar('\n');
			}else{
				print(dep[s]+dep[t]-2*dep[lca]+1);
				putchar('\n');
			}
		}
		return 0;
	}
	int q=read();
	for(int i=1;i<=q;++i){
		int s=read(),t=read(),o1=read(),o2=read(),r=read();
		Q[s].push_back({t,r,i});
	}
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j){
			f[j]="";
			F[j].clear();
		}
		vec.clear();
		dfs(i,i);
//		for(int j=1;j<=n;++j){
//			cerr<<i<<","<<j<<":"<<f[j]<<"\n"; 
//		}
		sort(vec.begin(),vec.end(),greater<>());
		for(auto arr:Q[i]){
			string now=f[arr[0]];
			int l=0,r=vec.size()-1;
			while(l<r){
				int mid=(l+r)>>1;
				if(vec[mid]>now)l=mid+1;
				else r=mid;
			}
			++l;
//			cerr<<now<<"->rk:"<<l<<"\n";
			if(l<=arr[1]){
				ans[arr[2]]=1;
			}else{
				ans[arr[2]]=0;
			}
		}
	} 
	for(int i=1;i<=q;++i){
		print(ans[i]);putchar('\n');
	}
	return 0;
}
/*
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/
