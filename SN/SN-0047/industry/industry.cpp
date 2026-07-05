//xiangaoxinsanchu xiaozizhuo SN-0047
#include<bits/stdc++.h>
#define ll long long
#define mod 98244353
#define N 100005
using namespace std;
namespace xzz{
	bool beg;
	int id,n,q,dep[N],dfn[N],cnt,st[21][N];
	vector<int> e[N];
	namespace bff1{
		int rt;
		void main(){
			for(int i=1;i<=n;i++)
				if(e[i].size()==n-1)	rt=i;
			while(q--){
				int s,t,r,ox,oy;
				cin>>s>>t>>ox>>oy>>r;
				if(r>=3){
					int x,y;
					if(!ox||s==t)	x=1;
					else	x=1+(s!=rt)+(t!=rt);
					if(!oy||s==t)	y=1;
					else	y=1+(s!=rt)+(t!=rt);
					cout<<x*y<<'\n';
					continue;
				}
				if(r==1){
					if(ox&&oy){
						if(s==t)	cout<<1<<'\n';
						else	cout<<1+(s!=rt)+(t!=rt)<<'\n';
					}
					else if(ox||oy)	cout<<1<<'\n';
					else	cout<<(s==t)<<'\n';
					continue;
				}
				if(r==2){
					int a[3]={0,0,0},b[3]={0,0,0},l1=0,l2=0,ans=0;
					if(!ox)	a[0]=s;
					else{
						if(s==t)	a[0]=s;
						else{
							a[0]=s,a[1]=t,l1=1;
							if(s!=rt&&t!=rt)	a[2]=rt,l1=2;
						}
					}
					if(!oy)	b[0]=t;
					else{
						if(s==t)	b[0]=s;
						else{
							b[0]=s,b[1]=t,l2=1;
							if(s!=rt&&t!=rt)	b[2]=rt,l2=2;
						}
					}
					for(int i=0;i<=l1;i++){
						for(int j=0;j<=l2;j++){
							if(!(a[i]!=b[j]&&a[i]!=rt&&b[j]!=rt))	ans++;
						}
					}
					cout<<ans<<'\n';
				}
			}
			exit(0);
		}
	}
	namespace bff2{
		int get(int u,int v){return dfn[u]<dfn[v]?u:v;}
		int lca(int u,int v){
			if(u==v)	return u;
			if((u=dfn[u])>(v=dfn[v]))	swap(u,v);
			int t=__lg(v-u++);
			return get(st[t][u],st[t][v-(1<<t)+1]);
		}
		void solve(int u,int f){
			dep[u]=dep[f]+1,dfn[u]=++cnt,st[0][dfn[u]]=f;
			for(auto v:e[u]){
				if(v==f)	continue;
				solve(v,u);
			}
		}
		void main(){
			solve(1,0);
			for(int i=1;i<=20;i++){
				for(int j=1;j+(1<<i)-1<=n;j++){
					st[i][j]=get(st[i-1][j],st[i-1][j+(1<<i-1)]);
				}
			}
			while(q--){
				int s,t,r,ox,oy;
				cin>>s>>t>>ox>>oy>>r;
				if(ox&&oy)	cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
				else if(ox||oy)	cout<<1<<'\n';
				else	cout<<(s==t)<<'\n';
			}
		}
	}
	int rk[2005][2005],tmp[N],p[N],h[N];
	vector<int> son[N];
	void dfs(int u,int f){
		h[u]=1;
		for(auto v:e[u]){
			if(v==f)	continue;
			dfs(v,u),h[u]=max(h[u],h[v]+1),son[u].push_back(v);
		}
	}
	void solve(int s){
		for(int i=1;i<=n;i++)	son[i].clear(),p[i]=i;
		dfs(s,0);
		sort(p+1,p+n+1,[=](int x,int y){return h[x]<h[y];});
		int tot=0;
		for(int i=1,l=1,r;i<=h[s];i++,l=r+1){
			r=l;
			while(r+1<=n&&h[p[r+1]]==i)	r++;
			for(int j=l;j<=r;j++){
				int u=p[j];
				sort(son[u].begin(),son[u].end(),[=](int x,int y){return rk[s][x]>rk[s][y];});
			}
			sort(p+l,p+r+1,[=](int u,int v){
				for(int i=0;i<min(son[u].size(),son[v].size());i++){
					if(rk[s][son[u][i]]!=rk[s][son[v][i]])	return rk[s][son[u][i]]<rk[s][son[v][i]];
				}
				return son[u].size()<son[v].size();
			});
			rk[s][p[l]]=++tot;
			for(int j=l+1;j<=r;j++){
				int u=p[j],v=p[j-1];
				if(son[u].size()==son[v].size()){
					bool flag=1;
					for(int k=0;k<son[u].size();k++){
						if(rk[s][son[u][k]]!=rk[s][son[v][k]]){
							flag=0;
							break;
						}
					}
					if(flag){
						rk[s][u]=tot;
						continue;
					}
				}
				rk[s][u]=++tot;
			}
		}
		for(int i=1;i<=n;i++)	tmp[i]=rk[s][p[i]];
		for(int i=n;i>=1;i--){
			if(tmp[i]!=tmp[i+1])	rk[s][p[i]]=n-i+1;
			else	rk[s][p[i]]=rk[s][p[i+1]];
		}
	}
	bool ed;
	void IO(){ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);}
	void main(){
		freopen("industry.in","r",stdin);
		freopen("industry.out","w",stdout);
		IO(),cerr<<(&beg-&ed)/1048576.0<<'\n';
		cin>>id>>n;
		for(int i=1,u,v;i<n;i++)	cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
		cin>>q;
		if(id==1)	bff1::main();
		if(id==2)	bff2::main();
		for(int i=1;i<=n;i++)	solve(i);
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(rk[s][t]<=r)	cout<<1<<'\n';
			else	cout<<0<<'\n';
		}
	}
}
signed main(){xzz::main();}

