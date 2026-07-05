#include<bits/stdc++.h>
using namespace std;
int c,n,m;
int dkmax[100005],dkci[100005],nd[100005],fa[21][100005],d[100005],lg[100005];
int f[2005][2005],qz[2005],siz[100005];
vector<int>s[2005];
vector<int>v[100005],T[100005];
queue<int>q;
void bfs(int rot){
	while(!q.empty())q.pop();
	if(rot!=1)for(int i=1;i<=n;++i)T[i].clear(),d[i]=0,siz[i]=0,s[i].clear(),qz[i]=0,fa[0][i]=0;
	q.emplace(rot),d[rot]=1;
	while(!q.empty()){
		int p=q.front();
		q.pop();
		for(auto i:v[p])if(d[i]==0){
			d[i]=d[p]+1,T[p].emplace_back(i),q.emplace(i),++siz[p],fa[0][i]=p;
			for(int j=1;j<20;++j)if(d[i]-(1<<j)>=1)fa[j][i]=fa[j-1][fa[j-1][i]];
		}
	}
	return;
}
void dfs1(int k){
	dkmax[k]=0,dkci[k]=0,nd[k]=-1;
	for(auto i:T[k]){
		dfs1(i);
		if(dkmax[k]<=dkmax[i]+1){
			nd[k]=i,dkci[k]=dkmax[k],dkmax[k]=dkmax[i]+1;
		}else if(dkci[k]<dkmax[i]+1)dkci[k]=dkmax[i]+1;
	}
	if(dkmax[k]==0)dkmax[k]=1;
	//cout<<k<<" "<<dkmax[k]<<" "<<dkci[k]<<" "<<nd[k]<<"\n";
	return;
}
void dfs2(int k){
	for(auto i:T[k]){
		int t=dkmax[k]+1;
		if(nd[k]==i)t=dkci[k]+1;
		if(t>=dkmax[i])dkci[i]=dkmax[i],dkmax[i]=t,nd[i]=k;
		else if(t>dkci[i])dkci[i]=t;
		dfs2(i);
	}
	//cout<<k<<" "<<dkmax[k]<<" "<<dkci[k]<<" "<<nd[k]<<"\n";
	return;
}
int lca(int x,int y,int las){
	if(x==y)return x;
	if(d[x]==d[y]){
		for(int j=las;j>=0;--j){
			if(d[x]-(1<<j)<1)continue;
			if(fa[j][x]!=fa[j][y]){
				x=fa[j][x],y=fa[j][y];
				return lca(x,y,j-1);
			}
		}
		return fa[0][x];
	}
	if(d[x]<d[y])swap(x,y);
	int p=lg[d[x]-d[y]];
	x=fa[p][x];
	return lca(x,y,20);
}
int cnt_jl(int x,int y){
	int z=lca(x,y,20);
	return d[x]-d[z]+1+d[y]-d[z];
}
void test1(){
	int rrtt=0;
	for(int i=1;i<=n;++i)if(v[i].size()>=2)rrtt=i;
	cin>>m;
	while(m--){
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		if(s==t){
			cout<<"1\n";
			continue;
		}
		if(s==rrtt||t==rrtt){
			if(x==0&&y==0){
				if(r==1)cout<<"0\n";
				else cout<<"1\n";
				continue;
			}
			if(x==0||y==0){
				if(r==1)cout<<"1\n";
				else cout<<"2\n";
				continue;
			}
			if(r==1)cout<<"2\n";
			else cout<<"4\n";
			continue;
		}
		if(x==0&&y==0){
			if(r<=2)cout<<"0\n";
			else cout<<"1\n";
			continue;
		}
		if(x==0||y==0){
			if(r==1)cout<<"1\n";
			else if(r==2)cout<<"2\n";
			else cout<<"3\n";
			continue;
		}
		if(r==1)cout<<"3\n";
		else if(r==2)cout<<"7\n";
		else cout<<"9\n";
	}
	return;
}
void test2(){
	cin>>m;
	while(m--){
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		if(x==0&&y==0){
			if(s==t)cout<<"1\n";
			else cout<<"0\n";
			continue;
		}
		if(x==0||y==0)cout<<"1\n";
		else cout<<cnt_jl(s,t)<<"\n";
	}
	return;
}
void test3(){
	cin>>m,dfs1(1),dfs2(1);
	while(m--){
		int oooo,ooooo,x,y,oooooo;
		cin>>x>>y>>oooo>>ooooo>>oooooo;
		if(x==y)cout<<"1\n";
		else{
			if(fa[0][x]==y||fa[0][y]==x){
				int t=dkmax[y]+1;
				if(nd[y]==x)t=dkci[y]+1;
				if(t==dkmax[x])cout<<"1\n";
				else cout<<"0\n";
			}else cout<<"0\n";
		}
	}
	return;
}
bool cmp1(int a,int b){
	return s[a]<s[b];
}
bool cmp3(int a,int b){
	return qz[a]>qz[b];
}
queue<int>qq;
vector<int>nb;
void test4(){
	for(int x=1;x<=n;++x){
		//for(int i=1;i<=n;++i)cout<<siz[i]<<" ";
		//cout<<"\n";
		nb.clear();
		int z=0,N=1;
		for(int i=1;i<=n;++i){
			if(T[i].size()==0){
				++z,qz[i]=N,s[fa[0][i]].emplace_back(N),--siz[fa[0][i]];
				if(siz[fa[0][i]]==0)nb.emplace_back(fa[0][i]);
			}
		}
		N+=z;
		while(N!=n+1){
			sort(nb.begin(),nb.end(),cmp1),qz[nb[0]]=N;
			int l=nb.size(),las=0;
			for(int i=1;i<l;++i){
				if(s[nb[i]]==s[nb[i-1]])qz[nb[i]]=qz[nb[i-1]];
				else N=N+(i-las),las=i,qz[nb[i]]=N;
			}
			N=N+(l-las);
			if(N==n+1)break;
			for(int i=l-1;i>=0;--i){
				s[fa[0][nb[i]]].emplace_back(qz[nb[i]]),--siz[fa[0][nb[i]]];
				if(siz[fa[0][nb[i]]]==0)qq.emplace(fa[0][nb[i]]);
			}
			nb.clear();
			while(!qq.empty())nb.emplace_back(qq.front()),qq.pop();
		}
		nb.clear();
		for(int i=1;i<=n;++i)nb.emplace_back(i);
		sort(nb.begin(),nb.end(),cmp3),f[x][nb[0]]=1,N=1;
		int las=0;
		for(int i=1;i<n;++i){
			if(qz[nb[i]]==qz[nb[i-1]])f[x][nb[i]]=f[x][nb[i-1]];
			else N=N+(i-las),f[x][nb[i]]=N,las=i;
		}
		/*for(int i=1;i<=n;++i)cout<<f[x][i]<<" ";
		cout<<"\n";
		for(int i=1;i<=n;++i)cout<<qz[i]<<" ";
		cout<<"\n\n";*/
		if(x!=n)bfs(x+1);
	}
	cin>>m;
	while(m--){
		int x,y,o,oo,r;
		cin>>x>>y>>o>>oo>>r;
		//cout<<cnt_jl(x,y)<<" "<<T[x].size()<<"\n";
		if(f[x][y]<=r)cout<<"1\n";
		else cout<<"0\n";
	}
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n,lg[1]=0;
	int now=2;
	for(int i=2;i<=n;++i){
		lg[i]=lg[i-1];
		if(now==i)++lg[i],now<<=1;
	}
	for(int i=1;i<n;++i){
		int a,b;
		cin>>a>>b,v[a].emplace_back(b),v[b].emplace_back(a);
	}
	bfs(1);
	if(c==1){
		test1();
		return 0;
	}
	if(c==2){
		test2();
		return 0;
	}
	if(c==3||c==4){
		test3();
		return 0;
	}
	test4();
	return 0;
}
