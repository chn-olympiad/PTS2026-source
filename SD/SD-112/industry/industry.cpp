#include<iostream>
#include<cstdio>
#include<vector>
#include<algorithm>
#include<cstring>
using namespace std;
const int N=2e5+5;
int ID,n,m;vector<int>gr[N];
int fa[N],dep[N],sz[N],hson[N],top[N],dfn[N],totd;
void dfs(int p){
	sz[p]=1;
	for(auto to:gr[p]){
		if(dep[to])continue;
		fa[to]=p,dep[to]=dep[p]+1,dfs(to),sz[p]+=sz[to];
		if(sz[to]>sz[hson[p]])hson[p]=to;
	}
}
void redfs(int p){
	dfn[p]=++totd;
	if(hson[p])top[hson[p]]=top[p],redfs(hson[p]);
	for(auto to:gr[p])if(!top[to])redfs(top[to]=to);
}
int tag[N<<2],t[N<<2];
#define mid ((l+r)>>1)
#define ls (p<<1)
#define rs (p<<1|1)
inline void push_up(int p){t[p]=t[ls]+t[rs];}
inline void make_tag(int p,int l,int r,int x){tag[p]=x,t[p]=(r-l+1)*x;}
inline void push_down(int p,int l,int r){if(tag[p]!=-1)make_tag(ls,l,mid,tag[p]),make_tag(rs,mid+1,r,tag[p]),tag[p]=-1;}
void update(int p,int l,int r,int L,int R,int x){
	if(l>=L&&r<=R)return make_tag(p,l,r,x);
	if(l>R||r<L)return ;
	push_down(p,l,r);
	update(ls,l,mid,L,R,x),update(rs,mid+1,r,L,R,x);
	push_up(p); 
}
int query(int p,int l,int r,int L,int R){
	if(l>=L&&r<=R)return t[p];
	if(l>R||r<L)return 0;
	push_down(p,l,r);
	return query(ls,l,mid,L,R)+query(rs,mid+1,r,L,R); 
}
void update(int u,int v,int x){
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		update(1,1,n,dfn[top[u]],dfn[u],x);
		u=fa[top[u]];
	}
	update(1,1,n,min(dfn[u],dfn[v]),max(dfn[u],dfn[v]),x);
}
int query(int u,int v){
	int ret=0;
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		ret+=query(1,1,n,dfn[top[u]],dfn[u]);
		u=fa[top[u]];
	}
	ret+=query(1,1,n,min(dfn[u],dfn[v]),max(dfn[u],dfn[v]));
	return ret;
}
int st[N];string s[N];
void dfs(int p,int fa){
	sz[p]=1;st[p]=1<<p;s[p]="";
	for(auto to:gr[p]){
		if(to==fa)continue;
		dfs(to,p),sz[p]+=sz[to],st[p]|=st[to];
	} 
	if(sz[p]==1)s[p]="0";
	else{
		vector<string>v;v.clear();
		for(int i=1;i<=n;i++)
			if((st[p]>>i)&1)v.push_back(s[i]);
		sort(v.begin(),v.end());
		s[p]="1";
		for(int i=(int)v.size()-1;~i;i--)s[p]+=v[i];
		s[p]+="1";
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>ID>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		gr[u].push_back(v),gr[v].push_back(u);
	}
	dfs(dep[1]=1);redfs(top[1]=1);
	memset(tag,-1,sizeof(tag));
	if(ID==1){
		int rt=0;
		for(int i=1;i<=n;i++)if((int)gr[i].size()==n-1)rt=i;
		cin>>m;
		for(int i=1,u,v,a,b,x;i<=m;i++){
			cin>>u>>v>>a>>b>>x;int res=0;
			vector<int>s,t;s.clear(),t.clear();
			if(!a)s.push_back(u);
			if(!b)t.push_back(v);
			if(a||b){
				while(dep[u]>dep[v]){
					if(a)s.push_back(u);
					if(b)t.push_back(u);
					u=fa[u];
				}
				while(dep[u]<dep[v]){
					if(a)s.push_back(v);
					if(b)t.push_back(v);
					v=fa[v];
				}
				while(u!=v){
					if(a)s.push_back(u),s.push_back(v);
					if(b)t.push_back(u),t.push_back(v);
					u=fa[u],v=fa[v];
				}
				if(a)s.push_back(u);
				if(b)t.push_back(u);
			}
			for(auto u:s)
				for(auto v:t){
					if(u==rt){
						if(x==1)res+=v==rt;
						else res++;
					}
					else {
						if(x==1)res+=u==v;
						else if(x==2)res+=v==rt||v==u;
						else res++;
					}
				}
			cout<<res<<'\n';
		}	
		return 0;
	}
	if(ID==2){
		cin>>m;
		for(int i=1,u,v,a,b,x;i<=m;i++){
			cin>>u>>v>>a>>b>>x;int res=0;
			if(!a)update(u,u,1);
			else update(u,v,1);
			if(!b)res+=query(v,v);
			else res+=query(u,v);
			if(!a)update(u,u,0);
			else update(u,v,0);
			cout<<res<<'\n';
		}
		return 0;	
	}
	cin>>m;
	for(int i=1,u,v,a,b,x;i<=m;i++){
		cin>>u>>v>>a>>b>>x;
		dfs(u,0);
//		for(int i=1;i<=n;i++)cout<<i<<":"<<s[i]<<' ';
//		cout<<endl;
		vector<string>t;t.clear();
		for(int i=1;i<=n;i++)t.push_back(s[i]);
		sort(t.begin(),t.end());
		for(int i=(int)t.size()-1,j=0;~i;i--){
			if(i==(int)t.size()-1||t[i]!=t[i+1])j++;
			if(t[i]==s[v]){cout<<1<<'\n';break;}
			else if(j>=x){cout<<0<<'\n';break;}
		}
	}
	return 0;
}

