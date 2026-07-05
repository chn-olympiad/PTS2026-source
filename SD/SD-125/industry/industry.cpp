#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 -o ${0%.*} $* && ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
using namespace std;
#define deb(a...) [&](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)
const int maxn=1e5+10;

int cas;
basic_string<int>G[maxn];

int dep[maxn],dfn[maxn],low[maxn],dfc;
int fa[__lg(maxn)+1][maxn];

void dfs(int u){
	dfn[u]=++dfc;
	dep[u]=dep[fa[0][u]]+1;
	for(int v:G[u]){
		if(v==fa[0][u])continue;
		fa[0][v]=u;
		dfs(v);
	}
	low[u]=dfc;
}



int qlca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	while(dep[u]>dep[v])u=fa[__lg(dep[u]-dep[v])][u];
	if(u==v)return u;
	for(int i=__lg(dep[u])+1;i--;){
		if(fa[i][u]!=fa[i][v])u=fa[i][u],v=fa[i][v];
	}return fa[0][u];
}

int qdis(int u,int v){
	return dep[u]+dep[v]-2*dep[qlca(u,v)];
}

int n,m;

void sol_cas2(){
	dfs(1);
	for(int i=1;i<=__lg(maxn);++i)
		for(int j=1;j<=n;++j)
			fa[i][j]=fa[i-1][fa[i-1][j]];
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		assert(r == 1);
		if(ox&&oy){
			cout<<1+qdis(s,t)<<'\n';
		}else cout<<(ox || oy || s==t)<<'\n';
	}
}



void sol_cas1(){
	int rt=0;for(int i=1;i<=n;++i)if(G[i].size() == n-1){
		rt=i;break;
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		basic_string<int>X,Y;
		X+=s;if(s!=t && ox){
			if(s==rt){
				X+=t;
			}else{
				if(t==rt)X+=rt;
				else X+=rt,X+=t;
			}
		}

		Y+=t;if(s!=t && oy){
			if(t==rt){
				Y+=s;
			}else{
				if(s==rt)Y+=rt;
				else Y+=rt,Y+=s;
			}
		}

		int ans=0;
		for(auto x:X)for(auto y:Y){
			int f=(x==y ? 1 : x!=rt&&y==rt? 2: x!=rt&&y!=rt? 3: x==rt&&y!=rt? 2: -1);
			ans+=(f<=r);
		}			
		cout<<ans<<'\n';
	}
}

vector<pair<basic_string<int>,int> > seq;//first: sons-rk, sorted; second: ha.
int rk[maxn];
map<basic_string<int>,int> ahu;
int ha[maxn];


void dfs(int u,int fa){
	basic_string<int> sons;
	for(int v:G[u])if(v!=fa){
		dfs(v,u);
		sons+=ha[v];
	}
	sort(sons.begin(),sons.end());
	ha[u]=(ahu[sons]?:ahu[sons]=ahu.size());
}

bool isgrt(basic_string<int> A,basic_string<int> B){
	int p=A.size(),q=B.size();
	for(int i=0;i<min(p,q);++i)
		if(rk[A[i]] > rk[B[i]])
			return 1;
		else if(rk[A[i]] < rk[B[i]])
			return 0;
	return p>q;
}
//rk init all 0
void dfs2(int u,int fa){
	if(rk[ha[u]])return;

	basic_string<int> sons;
	for(int v:G[u])if(v!=fa){
		dfs2(v,u);
		sons+=ha[v];
	}
	sort(sons.begin(),sons.end(),[](auto a,auto b){return rk[a]>rk[b];});
	//insert prv
	int l=0,r=seq.size();
	while(l<r){
		int md=((l+r)>>1);
		if(isgrt(sons,seq[md].first)){
			l=md+1;
		}else{
			r=md;
		}
	}
	seq.insert(seq.begin()+r,make_pair(sons,ha[u]));
	for(int i=0;i<(int)seq.size();++i)
		rk[seq[i].second]=i+1;
}

void sol_cas5678(){
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		dfs(s,0);
		dfs2(s,0);

		assert(ox==0 && oy==0);
		int f=1;
		for(int i=1;i<=n;++i){
			assert(rk[ha[i]]);
			f += (rk[ha[i]] > rk[ha[t]]);
		}
		cout<<(f<=r)<<'\n';
	}
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>cas;
	cin>>n;
	for(int i=1,u,v;i<n;++i)
		cin>>u>>v,G[u]+=v,G[v]+=u;
	if(cas==2){
		sol_cas2();exit(0);
	}
	if(cas==1){
		sol_cas1();exit(0);
	}
	// if(cas==5||cas==6||cas==7||cas==8){
		sol_cas5678();exit(0);
	// }
}