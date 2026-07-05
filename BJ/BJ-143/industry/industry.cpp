#include<bits/stdc++.h>
using namespace std;
#define dbg(x) cerr<<#x":"<<(x)<<' '
#define dbe(x) cerr<<#x":"<<(x)<<endl
#define eb emplace_back
#define ep emplace
#define endl '\n'
using ll=long long;
using vi=vector<int>;
using vl=vector<ll>;
using tp=tuple<int,int>;


struct IDT{
	vector<IDT>v;
	bool is_sort=true;
	IDT&operator=(const IDT&a){
		v=a.v;
		is_sort=a.is_sort;
		return *this;
	}
	IDT operator+(IDT&a){
		IDT vec=*this;
		a.sot();
		vec.v.eb(a);
		vec.is_sort=false;
		//vec.sot();
		return vec;
	}
	IDT&operator+=(IDT&a){return *this=*this+a;}
	bool operator==(IDT&a){
		int p=v.size(),q=a.v.size();
		sot();
		a.sot();
		if(p!=q)return false;
		for(int i=0;i<p;i++){
			if(v[i]!=a.v[i])return false;
		}
		return true;
	}
	bool operator!=(IDT&a){return !(*this==a);}
	bool operator<(IDT&a){
		int p=v.size(),q=a.v.size();
		sot();
		a.sot();
		for(int i=0;i<min(p,q);i++){
			if(v[i]!=a.v[i])return v[i]<a.v[i];
		}
		return p<q;
	}
	bool operator<=(IDT&a){return *this<a||*this==a;}
	bool operator>(IDT&a){return !(*this<=a);}
	bool operator>=(IDT&a){return !(*this<a);}
	void sot(){
		if(is_sort)return;
		for(auto o:v)o.sot();
		sort(v.begin(),v.end(),[&](IDT&a,IDT&b){return a>b;});
		is_sort=true;
	}
	friend ostream&operator<<(ostream& os,IDT&a){
		a.sot();
		os<<'{';
		for(auto o:a.v)os<<o;
		os<<'}';
		return os;
	}
};


/*struct IDT{
	vector<IDT>v;
	IDT&operator=(const IDT&a){
		v=a.v;
		return *this;
	}
	IDT operator+(const IDT&a){
		IDT vec=*this;
		vec.v.eb(a);
		vec.sot();
		return vec;
	}
	IDT&operator+=(const IDT&a){return *this=*this+a;}
	bool operator==(const IDT&a)const{
		int p=v.size(),q=a.v.size();
		if(p!=q)return false;
		for(int i=0;i<p;i++){
			if(v[i]!=a.v[i])return false;
		}
		return true;
	}
	bool operator!=(const IDT&a)const{return !(*this==a);}
	bool operator<(const IDT&a)const{
		int p=v.size(),q=a.v.size();
		for(int i=0;i<min(p,q);i++){
			if(v[i]!=a.v[i])return v[i]<a.v[i];
		}
		return p<q;
	}
	bool operator<=(const IDT&a)const{return *this<a||*this==a;}
	bool operator>(const IDT&a)const{return !(*this<=a);}
	bool operator>=(const IDT&a)const{return !(*this<a);}
	void sot(){
		sort(v.begin(),v.end(),[&](const IDT&a,const IDT&b){return b<a;});
	}
	friend ostream&operator<<(ostream& os,const IDT&a){
		os<<'{';
		for(auto o:a.v)os<<o;
		os<<'}';
		return os;
	}
};*/
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int C;
	cin>>C;
	int n;
	cin>>n;
	vector<vi>bian(n+1);
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		bian[u].eb(v);
		bian[v].eb(u);
	}
	
	const int KMX=20;
	vector<vi>bz(KMX+1,vi(n+1));
	vi dep(n+1);
	auto dfs2=[&](int u,int fa,auto&&dfs2)->void {
		dep[u]=dep[fa]+1;
		for(auto v:bian[u]){
			if(v==fa)continue;
			int p=bz[0][v]=u;
			for(int k=1;k<=KMX;k++){
				bz[k][v]=p=bz[k-1][p];
			}
			dfs2(v,u,dfs2);
		}
	};
	dfs2(1,0,dfs2);
	auto LCA=[&](int u,int v){
		if(dep[u]>dep[v])swap(u,v);
		for(int k=KMX;k>=0;k--){
			if(dep[bz[k][v]]>=dep[u])v=bz[k][v];
		}
		if(u==v)return u;
		for(int k=KMX;k>=0;k--){
			if(bz[k][u]!=bz[k][v])u=bz[k][u],v=bz[k][v];
		}
		return bz[0][u];
	};
	auto bj=[&](int u,int v){
		int lca=LCA(u,v);
		vi lst;
		while(u!=lca)lst.eb(u),u=bz[0][u];
		while(v!=lca)lst.eb(v),v=bz[0][v];
		lst.eb(lca);
		return lst;
	};
	
	
	
	vector<vector<IDT>>a(n+1,vector<IDT>(n+1));
	vi fa(n+1);
	auto dfs=[&](int u,int rt,auto&&dfs)->void {
		for(auto v:bian[u]){
			if(v==fa[u])continue;
			fa[v]=u;
			dfs(v,rt,dfs);
		}
		int p=u;
		//dbg(rt),dbg(u),dbe(p);
		while(p!=rt){
			//dbg(u),dbe(p);
			p=fa[p];
			a[rt][p]+=a[rt][u];
		}
	};
	vector<vector<IDT>>as(n+1);
	for(int i=1;i<=n;i++){
		fa[i]=0;
		dfs(i,i,dfs);
		as[i]=a[i];
		sort(as[i].begin()+1,as[i].end(),[&](IDT&a,IDT&b){
			return a>b;
		});
	}
	//for(int x=1;x<=n;x++){
	//	dbe(x);
	//	for(int y=1;y<=n;y++)cerr<<a[x][y]<<" \n"[y==n];
	//}
	//for(int x=1;x<=n;x++){
	//	dbe(x);
	//	for(int y=1;y<=n;y++)cerr<<as[x][y]<<" \n"[y==n];
	//}
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,R;
		cin>>s>>t>>ox>>oy>>R;
		vi S,T;
		if(ox==0)S={s};
		else S=bj(s,t);
		if(oy==0)T={t};
		else T=bj(s,t);
		int ans=0;
		for(auto x:S){
			for(auto y:T){
				//int p=1;
				//while(p<n&&as[x][p]!=a[x][y])p++;// yong er fen
				int l=1,r=n,mid,p=0;
				while(l<=r){
					mid=(l+r)/2;
					if(as[x][mid]<=a[x][y])r=mid-1,p=mid;
					else l=mid+1;
				}
				//p++;
				//dbg(x),dbg(y),dbe(p);
				ans+=(p<=R);
			}
		}
		cout<<ans<<endl;
	}
	
	return 0;
}