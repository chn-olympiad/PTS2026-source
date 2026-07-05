#include<bits/stdc++.h>
#define ll long long
using namespace std;

inline int read(){
	int s=0,k=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') k=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		s=(s<<3)+(s<<1)+(c^48);
		c=getchar();
	}
	return s*k;
}

const int N=1e5+5;
int n,Q;
vector<int>e[N];
struct que{
	int S,T,X,Y,B;
}qu[N];

namespace LCAF{
	int dep[N],dfn[N],lgn[N<<1],st[22][N<<1],tim;
	
	int cmin(int x,int y){
		return dep[x]<dep[y]?x:y;
	}
	
	void dfs(int x,int fa){
		st[0][++tim]=x;dfn[x]=tim;
		for(int v:e[x]){
			if(v==fa) continue;
			dep[v]=dep[x]+1;
			dfs(v,x);
			st[0][++tim]=x;
		}
	}
	
	int LCA(int x,int y){
		int l=dfn[x],r=dfn[y];
		if(l>r) swap(l,r);
		int mn=lgn[r-l+1];
		return cmin(st[mn][l],st[mn][r-(1<<mn)+1]);
	}
	
	int Dis(int x,int y){
		return dep[x]+dep[y]-2*dep[LCA(x,y)];
	}
	
	void init(){
		dfs(1,0);
		for(int i=2;i<=tim;i++) lgn[i]=lgn[i>>1]+1;
		for(int j=1;j<=lgn[tim];j++)
			for(int i=1;i+(1<<j)-1<=tim;i++)
				st[j][i]=cmin(st[j-1][i],st[j-1][i+(1<<j-1)]);
	}
}
using LCAF::LCA;
using LCAF::Dis;

namespace subtask1{
	int rt;
	
	vector<int> get(int x,int y,int op){
		if(op==0) return vector<int>({x});
		vector<int>ans({x});
		if(x!=y) ans.push_back(y);
		if(x!=rt&&y!=rt) ans.push_back(rt);
		return ans;
	}
	
	void solve(){
		for(int i=1;i<=n;i++)
			if(e[i].size()==n-1){
				rt=i;
				break;
			}
		for(int i=1;i<=Q;i++){
			int S=qu[i].S,T=qu[i].T,X=qu[i].X,Y=qu[i].Y,B=qu[i].B;
			vector<int> A=get(S,T,X),C=get(T,S,Y);
			int ans=0;
			for(int x:A)
				for(int y:C){
					int rk=0;
					if(x==y) rk=1;
					else if(x==rt) rk=2;
					else if(y==rt) rk=2;
					else rk=3;
					if(rk<=B) ans++;
				}
			printf("%d\n",ans);
		}
	}
}

namespace subtask2{
	void solve(){
		for(int i=1;i<=Q;i++){
			int S=qu[i].S,T=qu[i].T,X=qu[i].X,Y=qu[i].Y,B=qu[i].B;
			int ans=0;
			if(X==0&&Y==0){
				if(S!=T) ans=0;
				else ans=1;
			}
			else if(X==0&&Y==1){
				ans=1;
			}
			else if(X==1&&Y==0){
				ans=1;
			}
			else ans=Dis(S,T)+1;
			printf("%d\n",ans);
		}
	}
}

namespace subtaskot{
	int mxdep[N],dep[N],rk[N],p[N],fat[N];
	vector<pair<int,int> >val[N];
	
	void dfs(int x,int fa){
		mxdep[x]=1;
		for(int v:e[x]){
			if(v==fa) continue;
			fat[v]=x;
			dep[v]=dep[x]+1;
			dfs(v,x);
			mxdep[x]=max(mxdep[x],mxdep[v]+1);
		}
	}
	
	vector<int>vec[N];
	
	int solve(int rt){
		for(int i=1;i<=n;i++) vec[mxdep[i]].push_back(i);
		for(int T=1;T<=n;T++){
			int cnt=0;
			for(int x:vec[T]){
				for(int v:e[x]){
					if(v==fat[x]) continue;
					val[x].emplace_back(mxdep[v],rk[v]);
				}
				sort(val[x].begin(),val[x].end(),greater<pair<int,int> >());
				p[++cnt]=x;
			}
			sort(p+1,p+1+cnt,[&](int x,int y){
				return val[x]>val[y];
			});
			int tot=0;
			for(int i=1;i<=cnt;i++){
				if(i==1||val[p[i]]!=val[p[i-1]]) tot++;
				rk[p[i]]=cnt-tot+1;
			}
		}
		int ans=1;
		for(int i=1;i<=n;i++)
			if(make_pair(mxdep[i],rk[i])>make_pair(mxdep[rt],rk[rt])) ans++;
//		for(int i=1;i<=n;i++) printf("%d %d %d\n",i,mxdep[i],rk[i]);
//		cout<<ans<<endl;
		for(int i=1;i<=n;i++) vec[i].clear();
		for(int i=1;i<=n;i++) val[i].clear();
		return ans;
	}
	
	void solve(){
		for(int i=1;i<=Q;i++){
			int S=qu[i].S,T=qu[i].T,B=qu[i].B;
			fat[S]=0;dfs(S,0);
			int ans=solve(T);
			if(ans<=B) printf("1\n");
			else printf("0\n");
		}
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int ID=read();
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	Q=read();
	for(int i=1;i<=Q;i++){
		int S=read(),T=read(),X=read(),Y=read(),B=read();
		qu[i]={S,T,X,Y,B};
	}
	LCAF::init();
	if(ID==1) subtask1::solve();
	else if(ID==2) subtask2::solve();
	else subtaskot::solve();
	return 0;
}

