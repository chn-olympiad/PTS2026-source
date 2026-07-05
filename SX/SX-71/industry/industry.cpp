#include <bits/stdc++.h>
using namespace std;
//#define int long long
#define endl '\n'
const int N=1e5+10;
vector<int> G1[N];
int n;
int cnt[N],dep[N],fah[N],siz[N],son[N],pm[N];
vector<int> X,Y;
void dfs(int x,int fa){
	fah[x]=fa;dep[x]=dep[fa]+1;
	int mxsiz=-1;
	for(auto i:G1[x]){
		if(i==fa) continue;
		dfs(i,x);
		siz[x]++;
		if(siz[i]>mxsiz){
			son[x]=i;mxsiz=siz[i];
		}else if(siz[i]==mxsiz){
			int a=son[x],b=i;
			bool canb=false;
			while(a!=0&&b!=0){
				a=son[a],b=son[b];
				if(siz[a]<siz[b]){
					canb=true;break;
				}else if(siz[a]>siz[b]) break;
			}
			if(canb) son[x]=i;
		}
	}
	return ;
}
int lca(int x,int y,bool ist){
	if(dep[x]<dep[y]) swap(x,y);
	while(dep[x]!=dep[y]){
		if(ist) Y.push_back(x);
		else X.push_back(x);
		x=fah[x];
	}
	while(x!=y){
		if(ist) Y.push_back(x),Y.push_back(y);
		else X.push_back(x),X.push_back(y);
		x=fah[x],y=fah[y];
	}
	if(ist) Y.push_back(x);
	else X.push_back(x);
	return x;
}
bool cmp(int a,int b){
	int cnta=0,cntb=0;
	int yaa=a,ybb=b;
	//cout<<a<<' '<<b<<" ";
	while(son[a]!=0){
		a=son[a];
		cnta++;
	}
	while(son[b]!=0){
		b=son[b];
		cntb++;
	}
	if(cnta==cntb){
		while(a!=yaa&&b!=ybb){
			a=fah[a],b=fah[b];
			if(siz[a]!=siz[b]){
				//cout<<(bool)(siz[a]>siz[b])<<'\n';
				return siz[a]>siz[b];
			}
		}
		//cout<<false<<'\n';
		return false;
	}else{
		//cout<<(bool)(cnta>cntb)<<'\n';
		return cnta>cntb;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,m;cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		cnt[u]++;cnt[v]++;
		G1[u].push_back(v);
		G1[v].push_back(u);
	}
	if(c==1){
		int gen=0;
		for(int i=1;i<=n;i++){
			if(cnt[i]==(n-1)){
				gen=i;break;
			}
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			X.clear();Y.clear();
			if(ox){
				X.push_back(gen);
				if(s!=gen) X.push_back(s);
				if(t!=gen) X.push_back(t);
			}else X.push_back(s);
			if(oy){
				Y.push_back(gen);
				if(s!=gen) Y.push_back(s);
				if(t!=gen) Y.push_back(t);
			}else Y.push_back(t);
			int ans=0;
			for(auto i:X){
				if(i==gen){
					for(auto j:Y){
						int u;
						if(j==gen) u=1;
						else u=2;
						if(u<=r) ans++;
					}
				}else{
					for(auto j:Y){
						int u;
						if(j==gen) u=2;
						else if(j==i) u=1;
						else u=3;
						if(u<=r) ans++;
					}
				}
			}
			cout<<ans<<endl;
		}
	}else if(c>=3&&c<=14){
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			int ans=0;
			X.clear();Y.clear();
			for(int i=1;i<=n;i++){
				dep[i]=0;siz[i]=0;fah[i]=0;son[i]=0;
			}
			dfs(s,0);
			int lc;
			if(oy==1) lc=lca(s,t,1);
			else Y.push_back(t);
			vector<int> px;
			for(int i=1;i<=n;i++) px.push_back(i);
			sort(px.begin(),px.end(),cmp);
			pm[px[0]]=1;
			for(int i=1;i<(int)px.size();i++){
				if(cmp(px[i-1],px[i])) pm[px[i]]=i+1;
				else pm[px[i]]=pm[px[i-1]];
			}

//			for(int i=1;i<=n;i++) cout<<pm[i]<<'*';
//			cout<<'\n';
//			for(int i=1;i<=n;i++){
//				if(son[i]==0) cout<<i<<' ';
//			}
//			cout<<'\n';

			for(auto i:Y){
				if(pm[i]<=r) ans++;
			}
			cout<<ans<<endl;
		}
	}else if(c==2){
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			int ans=0;
			X.clear();Y.clear();
			for(int i=1;i<=n;i++){
				dep[i]=0;siz[i]=0;fah[i]=0;son[i]=0;
			}
			dfs(s,0);
			if(ox==1) lca(s,t,0);
			else X.push_back(s);
			if(oy==1) lca(s,t,1);
			else Y.push_back(t);
			for(auto i:X){
				for(auto j:Y){
					if(i==j) ans++;
				}
			}
			cout<<ans<<endl;
		}
	}else{
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			int ans=0;
			X.clear();Y.clear();
			for(int i=1;i<=n;i++){
				dep[i]=0;siz[i]=0;fah[i]=0;son[i]=0;
			}
			dfs(s,0);
			if(ox==1) lca(s,t,0);
			else X.push_back(s);
			if(oy==1) lca(s,t,1);
			else Y.push_back(t);
			for(auto k:X){
				for(int i=1;i<=n;i++){
					dep[i]=0;siz[i]=0;fah[i]=0;son[i]=0;
				}
				dfs(k,0);
				vector<int> px;
				for(int i=1;i<=n;i++) px.push_back(i);
				sort(px.begin(),px.end(),cmp);
				pm[px[0]]=1;
				for(int i=1;i<(int)px.size();i++){
					if(cmp(px[i-1],px[i])) pm[px[i]]=i+1;
					else pm[px[i]]=pm[px[i-1]];
				}
				for(auto j:Y){
					if(pm[j]<=r) ans++;
				}
			}
			cout<<ans<<endl;
		}
	}
	return 0;
}