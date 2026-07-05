#include<bits/stdc++.h>
using namespace std;
int Case;
namespace Solve_A{
	int n,q,rt;
	int deg[100005];
	int ask(int x,int y,int sum){
		if(x==y)	return (sum>=1);
		if(x==rt&&y!=rt)	return (sum>=2);
		if(x!=rt&&y==rt)	return (sum>=2);
		return (sum>=3);
	}
	int solve(int x,int y,int opA,int opB,int sum){
		vector<int> nowA,nowB;
		if(opA==0)	nowA.push_back(x);
		else{
			if(x==y)	nowA.push_back(x);
			else	if(x==rt||y==rt){nowA.push_back(x);nowA.push_back(y);}
			else{nowA.push_back(x);nowA.push_back(y);nowA.push_back(rt);}
		}
		if(opB==0)	nowB.push_back(y);
		else{
			if(x==y)	nowB.push_back(x);
			else	if(x==rt||y==rt){nowB.push_back(x);nowB.push_back(y);}
			else{nowB.push_back(x);nowB.push_back(y);nowB.push_back(rt);}
		}
		int ans=0;
		for(int i=0;i<nowA.size();i++)
			for(int j=0;j<nowB.size();j++)
				ans+=ask(nowA[i],nowB[j],sum);
		return ans;
	}
	void solve(){
		cin>>n;
		for(int i=2;i<=n;i++){int x,y;cin>>x>>y;deg[x]++;deg[y]++;}
		for(int i=1;i<=n;i++)	if(deg[i]>1){rt=i;break;}
		cin>>q;
		while(q--){int x,y,opA,opB,sum;cin>>x>>y>>opA>>opB>>sum;cout<<solve(x,y,opA,opB,sum)<<"\n";}
	}
}
namespace Solve_B{
	int n,q;
	struct edge{int to,nxt;};
	struct edge E[200005];
	int head[100005],cntE;
	void add(int x,int y){E[++cntE]=edge{y,head[x]};head[x]=cntE;}
	int dep[100005];
	int dfn[100005],ST[20][100005],num;
	void dfs(int x,int pre){
		dep[x]=dep[pre]+1;
		dfn[x]=++num;ST[0][num]=pre;
		for(int i=head[x];i;i=E[i].nxt){
			int y=E[i].to;
			if(y==pre)	continue;
			dfs(y,x);
		}
	}
	#define argmin(x,y) ((dfn[x]<dfn[y])?(x):(y))
	void ST_pre(){
		for(int i=1;(1<<i)<=n;i++)
			for(int j=1;(j+(1<<i)-1)<=n;j++)
				ST[i][j]=argmin(ST[i-1][j],ST[i-1][j+(1<<(i-1))]);
	}
	int ST_ask(int l,int r){int k=31^__builtin_clz(r-l+1);return argmin(ST[k][l],ST[k][r-(1<<k)+1]);}
	int LCA_ask(int x,int y){if(x==y){return x;}if(dfn[x]>dfn[y]){swap(x,y);}return ST_ask(dfn[x]+1,dfn[y]);}
	int dist(int x,int y){return dep[x]+dep[y]-(dep[LCA_ask(x,y)]<<1)+1;}
	int solve(int x,int y,int opA,int opB){
		if(opA==0&&opB==0)	return (x==y);
		if(opA==0||opB==0)	return 1;
		return dist(x,y);
	}
	void solve(){
		cin>>n;
		for(int i=2;i<=n;i++){int x,y;cin>>x>>y;add(x,y);add(y,x);}
		cin>>q;dfs(1,0);ST_pre();
		while(q--){int x,y,opA,opB,sum;cin>>x>>y>>opA>>opB>>sum;cout<<solve(x,y,opA,opB)<<"\n";}
	}
}
namespace Solve_C{
	int n,q;
	string S[2005];
	struct edge{int to,nxt;};
	struct edge E[4005];
	int head[2005],cntE;
	void add(int x,int y){E[++cntE]=edge{y,head[x]};head[x]=cntE;}
	struct node{int id,x,k;};
	vector<node> vis[2005];
	int ans[2005];
	bool cmp(int x,int y){return S[x]>S[y];}
	void dfs(int x,int pre){
		vector<int> p;S[x].resize(0);
		for(int i=head[x];i;i=E[i].nxt){
			int y=E[i].to;
			if(y==pre)	continue;
			dfs(y,x);p.push_back(y);
		}
		sort(p.begin(),p.end(),cmp);
		for(int i=0;i<p.size();i++){S[x]+="1";S[x]+=S[p[i]];S[x]+="0";}
	}
	int p[2005],rk[2005];
	void query(int id){
		iota(p+1,p+n+1,1);dfs(id,0);sort(p+1,p+n+1,cmp);
		for(int i=1;i<=n;i++)	rk[i]=lower_bound(p+1,p+n+1,i,cmp)-p;
		for(int i=0;i<vis[id].size();i++)
			ans[vis[id][i].id]=(rk[vis[id][i].x]<=vis[id][i].k);
	}
	void solve(){
		cin>>n;
		for(int i=2;i<=n;i++){int x,y;cin>>x>>y;add(x,y);add(y,x);}
		cin>>q;
		for(int i=1;i<=q;i++){int x,y,opA,opB,sum;cin>>x>>y>>opA>>opB>>sum;vis[x].push_back(node{i,y,sum});}
		for(int i=1;i<=n;i++)	query(i);
		for(int i=1;i<=q;i++)	cout<<ans[i]<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>Case;
	if(Case==1){Solve_A::solve();return 0;}
	if(Case==2){Solve_B::solve();return 0;}
	if(Case==5||Case==6||Case==7||Case==8){Solve_C::solve();return 0;}
	return 0;
}
