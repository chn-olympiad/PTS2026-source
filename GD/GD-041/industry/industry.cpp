#include<bits/stdc++.h>
using namespace std;
const int N=100005;
int c,n,m,ans[N],lv[N],mn[N],sz[N],fa[N];
struct Ques{
	int id,x,r;
};
struct LV{
	int id;
	vector<int>a;
	bool operator >(const LV &x)const{
		int mn=min(a.size(),x.a.size());
		for(int i=0;i<mn;i++){
			if(a[i]>x.a[i])return 1;
			if(a[i]<x.a[i])return 0;
		}
		return a.size()>x.a.size();
	}
	bool operator ==(const LV &x){
		if(a.size()!=x.a.size())return 0;
		for(int i=0;i<int(a.size());i++)
			if(a[i]!=x.a[i])return 0;
		return 1;
	}
}bj[N];
bool cmp(int x,int y){return x>y;} 
vector<int>G[N];
vector<Ques>Q[N];
void dfs(int u){
	for(int v:G[u]){
		if(v==fa[u])continue;
		sz[u]++,fa[v]=u;
		dfs(v);
	}
}
void solve(int rt){
	for(int i=1;i<=n;i++)
		sz[i]=0;
	fa[rt]=0,dfs(rt);
	priority_queue<LV,vector<LV>,greater<LV> >q;
	for(int i=1;i<=n;i++){
		bj[i].id=i,mn[i]=0;
		if(!sz[i])bj[i].a.clear(),q.push(bj[i]);
	}
	LV lst={0,vector<int>{}};
	int nw=1,pw=n,gg=0;
	vector<int>pd;
	while(!q.empty()){
		LV x=q.top();q.pop();
		int u=x.id;
		if(x==lst)lv[u]=nw,pd.push_back(u),gg++;
		else{
			pw-=gg,gg=1;
			for(int x:pd)mn[x]=pw+1;
			pd.clear();
			lv[u]=++nw,pd.push_back(u);
		}
		if(--sz[fa[u]]==0){
			int x=fa[u];bj[x].a.clear();
			for(int v:G[x]){
				if(v==fa[x])continue;
				bj[x].a.push_back(lv[v]);
			}
			sort(bj[x].a.begin(),bj[x].a.end(),cmp);
			q.push(bj[x]);
		}
	}pw-=gg; 
	for(int x:pd)mn[x]=pw+1;
	for(Ques x:Q[rt]){
		int u=x.x;
		ans[x.id]=mn[u]<=x.r;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		int u,v;scanf("%d%d",&u,&v);
		G[u].push_back(v),G[v].push_back(u);
	}
	scanf("%d",&m);
	for(int i=1;i<=m;i++){
		int s,t,op1,op2,r;
		scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
		Q[s].push_back({i,t,r});
	}
	for(int i=1;i<=n;i++)
		solve(i);
	for(int i=1;i<=m;i++)
		printf("%d\n",ans[i]);
	
	return 0;
} 
