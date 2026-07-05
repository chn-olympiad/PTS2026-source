#include<bits/stdc++.h>
#define x0 x_0
#define x1 x_1
#define y0 y_0
#define y1 y_1
#define yn y_n
#define j0 j_0
#define j1 j_1
#define jn j_n
#define k0 k_0
#define k1 k_1
#define d0 d_0
#define d1 d_1
#define LL long long
#define LD long double
#define Big __int128
#define STR string
#define US unsigned
#define ZPB push_back
#define ZPF push_front
#define PPB pop_back
#define PPF pop_front
#define next NXTNXT
#define UPB upper_bound
#define LWB lower_bound
#define mem(x,val) memset(x,val,sizeof(x))
using namespace std;
int c,n,m;
vector<int> G[100010];
namespace Subtask1{
	int cnt[100010],imp;
	vector<int> X,Y;
	int f(int x,int y){
		if(x==imp) return (y==imp ? 1 : 2);
		// x!=imp
		if(y==x) return 1;
		if(y==imp) return 2;
		return 3;
	}
	void solve(){
		for(int i=1;i<n;++i){
			int u,v;
			cin>>u>>v,G[u].ZPB(v),G[v].ZPB(u),++cnt[u],++cnt[v];
		}
		for(int i=1;i<=n;++i)
			if(cnt[i]==n-1) {imp=i;break;}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r,X.clear(),Y.clear();
			if(!ox) X.ZPB(s);
			else{
				if(s==imp && t==imp) X.ZPB(imp);
				else if(s==imp || t==imp) X.ZPB(s),X.ZPB(t);
				else X.ZPB(s),X.ZPB(t),X.ZPB(imp);
			}
			if(!oy) Y.ZPB(t);
			else{
				if(s==imp && t==imp) Y.ZPB(imp);
				else if(s==imp || t==imp) Y.ZPB(s),Y.ZPB(t);
				else Y.ZPB(s),Y.ZPB(t),Y.ZPB(imp);
			}
			for(int i=0;i<(int)X.size();++i)
				for(int j=0;j<(int)Y.size();++j) ans+=(f(X[i],Y[j])<=r);
			cout<<ans<<"\n";
		}
		exit(0);
	}
}
namespace Subtask2{
	struct qnode{
		int s,t,ox,oy,r;
		void in() {cin>>s>>t>>ox>>oy>>r;return ;}
	}qst[100010];
	vector<int> a[2010],ls;
	bitset<2010> tag;
	int ans[2010],rk[2010];
	int mp[4000010];
	queue<int> que;
	int cmp(int x,int y){
		// comp by x>y
		// 0 : =
		// -1: <
		// 1: >
		if(!a[x].size() && !a[y].size()) return 0;
		if(!a[x].size() && a[y].size()) return -1;
		if(a[x].size() && !a[y].size()) return 1;
		if(mp[x*(n+1)+y]!=2) return mp[x*(n+1)+y];
		que.push(x*(n+1)+y);
		int sz=min(a[x].size(),a[y].size());
		for(int i=0;i<sz;++i){
			int val=cmp(a[x][i],a[y][i]);
			if(!val) continue;
			return mp[x*(n+1)+y]=val;
		}
		return mp[x*(n+1)+y]=0;
	}
	int comp(int x,int y){
		int val=cmp(x,y);
		if(val) return (val==-1 ? 0 : 1);
		return (x>y);
	}
	void LRZ(vector<int> &a,int l,int r){
		if(l>=r) return ;
		int mid=(l+r)>>1;
		LRZ(a,l,mid),LRZ(a,mid+1,r);
		vector<int> b;
		int x=l,y=mid+1;
		for(int i=l;i<=r;++i){
			if(x<=mid && (y>r || comp(a[x],a[y]))) b.ZPB(a[x]),++x;
			else b.ZPB(a[y]),++y;
		}
		for(int i=l,j=0;i<=r;++i,++j) a[i]=b[j];
		return ;
	}
	void dfs(int x,int fa){
		for(int i=0;i<(int)G[x].size();++i){
			int u=G[x][i];
			if(u==fa) continue;
			dfs(u,x),a[x].ZPB(u);
		}
		LRZ(a[x],0,(int)a[x].size()-1);
		return ;
	}
	void solve(){
		for(int i=1;i<n;++i){
			int u,v;
			cin>>u>>v,G[u].ZPB(v),G[v].ZPB(u);
		}
		cin>>m;
		for(int i=1;i<=m;++i) qst[i].in(),tag[qst[i].s]=1;
		for(int i=0;i<4000010;++i) mp[i]=2;
		for(int i=1;i<=n;++i){
			if(!tag[i]) continue;
			for(int j=1;j<=n;++j) a[j].clear();
			while(que.size()) mp[que.front()]=2,que.pop();
			dfs(i,0),ls.clear();
			for(int j=1;j<=n;++j) ls.ZPB(j);
			LRZ(ls,0,(int)ls.size()-1),rk[0]=1;
			for(int j=0;j<n-1;++j){
				int val=cmp(ls[j],ls[j+1]);
				if(!val) rk[ls[j+1]]=rk[ls[j]];
				else rk[ls[j+1]]=j+2;
			}
			for(int j=1;j<=m;++j)
				if(qst[j].s==i) ans[j]=(rk[qst[j].t]<=qst[j].r);
		}
		for(int i=1;i<=m;++i) cout<<ans[i]<<"\n";
		exit(0);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	if(c==1) Subtask1::solve();
	if(c>=5 && c<=8) Subtask2::solve();
	return 0;
}

/*
input1:

5
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

output1:

1
0
1
1
0
1

*/
