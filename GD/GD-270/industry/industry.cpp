#include <bits/stdc++.h>
#define up(a,b,c) for(int (a)=(b);(a)<=(c);(a)++)
#define dn(a,b,c) for(int (a)=(b);(a)>=(c):(a)--)
#define fst first
#define sed second
#define Max(x,y) (((x)>(y))?(x):(y))
#define Min(x,y) (((x)<(y))?(x):(y))
using namespace std;
using vi=vector<int>;
using ll=long long;
namespace my{
	constexpr int N=2006;
	string S[N][N];
	vi g[N];
	int n,Q,rank[N][N],dep[N],father[N];
	void dfsi(int x,int fa){
		dep[x]=dep[fa]+1;
		father[x]=fa;
		for(int v:g[x]){
			if(v==fa)continue;
			dfsi(v,x);
		}
	}
	vector<string> dfsSon(int x,int fa,int root){
		vector<string>ret={S[root][x]};
		for(int v:g[x]){
			if(v==fa)continue;
			vector<string> SonString=dfsSon(v,x,root);
			for(string u:SonString)ret.push_back(u);
		}
		return ret;
	}
	void dfs(int x,int fa,int root){
		for(int v:g[x])if(v!=fa)dfs(v,x,root);
		if(g[x].size()-(fa>0)==0){
			S[root][x]="0";
			return ;
		}else {
			vector<string>son;
			for(int v:g[x]){
				if(v==fa)continue;
				vector<string> SonString=dfsSon(v,x,root);
				for(string u:SonString)son.push_back(u);
			}
			sort(son.begin(),son.end(),[&](string x,string y){
				int xlen=static_cast<int>(x.length()),ylen=static_cast<int>(y.length());
				if(xlen!=ylen)return xlen<ylen;
				return x<y;
			});
			string ts;
			ts="1";
			for(string v:son)ts+=v;
			ts+="2";
			S[root][x]=ts;
		}
	}
	inline void SOLVE(){
		cin>>n;up(i,2,n){
			int x,y;cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}dfsi(1,0);
		cin>>Q;
		up(i,1,n)dfs(i,0,i);
		up(i,1,n){
			vector<pair<string,int>>rk;
			up(j,1,n)rk.push_back({S[i][j],j});
			sort(rk.begin(),rk.end(),[&](pair<string,int>x,pair<string,int>y){
				if(x.fst==y.fst)return x.sed<y.sed;
				int xlen=static_cast<int>(x.fst.length()),ylen=static_cast<int>(y.fst.length());
				if(xlen!=ylen)return xlen>ylen;
				return x.fst>y.fst;
			});
			up(j,0,n-1){
				int k=j;while(k+1<n&&rk[k+1].fst==rk[j].fst)k++;
				up(t,j,k)rank[i][rk[t].sed]=j+1;
				j=k;
			}
		}
//		up(i,1,n)up(j,1,n)cout<<rank[i][j]<<" \n"[j==n];
//		up(i,1,n){
//			up(j,1,n)cout<<S[i][j]<<'\n';
//			cout<<'\n';
//		}
		while(Q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vi sin,tin;
			if(!ox)sin.push_back(s);
			else {
				int x=s,y=t;
				while(dep[x]>dep[y])sin.push_back(x),x=father[x];
				while(dep[y]>dep[x])sin.push_back(y),y=father[y];
				while(x!=y)sin.push_back(x),sin.push_back(y),x=father[x],y=father[y];
				sin.push_back(x);
			}
			if(!oy)tin.push_back(t);
			else {
				int x=s,y=t;
				while(dep[x]>dep[y])tin.push_back(x),x=father[x];
				while(dep[y]>dep[x])tin.push_back(y),y=father[y];
				while(x!=y)tin.push_back(x),tin.push_back(y),x=father[x],y=father[y];
				tin.push_back(x);
			}ll ans=0;
			for(int i:sin)for(int j:tin)if(rank[i][j]<=r)ans++;
			cout<<ans<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
	int _=1;cin>>_;_=1;while(_--)my::SOLVE();return 0;
}
