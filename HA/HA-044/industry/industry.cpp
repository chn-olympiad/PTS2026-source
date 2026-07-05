#include <bits/stdc++.h>
//#define int long long
using namespace std;
const int MAXN=1e5+10,MAXM=1e5+10;
const long long INF=0x3f3f3f3f,INFLL=0x3f3f3f3f3f3f3f3fll;
int c,n,m,x;
vector<int> G[MAXN];
//1
int f(int a,int b){
	if(a==x) return (b==x?1:2);
	else if(b==x) return 2;
	else return (a==b?1:3);
}
//2
int fa[MAXN][25],dep[MAXN];

void dfs(int u){
	for(int i=1;i<=20;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:G[u]){
		if(v!=fa[u][0]) dep[v]=dep[u]+1,fa[v][0]=u,dfs(v);
	}
}
int lca(int u,int v){
	if(dep[u]>dep[v]) swap(u,v);
	for(int i=20;i>=0;i--){
		if(dep[v]-dep[u]>=(1<<i)) v=fa[v][i];
	}
	for(int i=20;i>=0;i--){
		if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	}
	return (u==v?u:fa[u][0]);
}
//3~11
struct Node{
	vector<int> vec;
	int id;
	bool operator<(Node b) const {
		return vec>b.vec;
	}
};
struct Edge{
	int u,v,rk,nxt;
	bool vis1;
} E[MAXN*2];
struct Query{
	int t,r,id;
};
int tot,rk=1,head[MAXN],cur[MAXN],cd[MAXN],ans[MAXN],now[MAXN];
priority_queue<Node> q1,q2; 
void add_edge(int u,int v){
	E[tot]={u,v,0,head[u],0};
	cur[u]=head[u]=tot++;
}
vector<Query> Q[MAXN];
int cc[MAXN*2];
int lowbit(int x){
	return x&-x;
}
void upd(int p,int k){
	while(p<=rk) cc[p]+=k,p+=lowbit(p);
}
int query(int p){
	int res=0;
	while(p) res+=cc[p],p-=lowbit(p);
	return res;
}
void dfs2(int u,int fa){
	for(int i=head[u];i>=0;i=E[i].nxt){
		if(E[i].v==fa) continue;
		now[E[i].v]=E[i].rk;
		upd(E[i].rk,1);
		dfs2(E[i].v,u); 
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	memset(head,-1,sizeof(head));
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
		add_edge(u,v),add_edge(v,u);
	}
	cin>>m;
//	x=n+1;
	for(x=1;x<=n;x++){
		if(G[x].size()==n-1) break;
	}
	if(x<=n){
		vector<int> a,b;
		for(int i=1,s,t,ox,oy,r,cnt;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			a.clear(),b.clear();
			if(ox){
				if(s==t) a.push_back(s);
				else if(s==x||t==x) a.push_back(s),a.push_back(t);
				else a.push_back(s),a.push_back(t),a.push_back(x);
			}
			else a.push_back(s);
			
			if(oy){
				if(s==t) b.push_back(s);
				else if(s==x||t==x) b.push_back(s),b.push_back(t);
				else b.push_back(s),b.push_back(t),b.push_back(x);
			}
			else b.push_back(t);
			cnt=0;
			for(int u:a){
				for(int v:b){
					if(f(u,v)<=r) cnt++;
				}
			}
			cout<<cnt<<"\n";
		}
	}
	else if(c==2){
		dep[1]=1,fa[1][0]=0,dfs(1);
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0){
				if(oy==1||s==t) cout<<"1\n";
				else cout<<"0\n"; 
			}
			else if(oy==0) cout<<"1\n";
			else{
				int z=lca(s,t);
				cout<<dep[s]+dep[t]-dep[z]*2+1<<"\n";
			}
		}
	}
	else{
		vector<int> lst; 
		for(int i=1;i<=n;i++){
			if(G[i].size()==1) q2.push({lst,head[i]^1}),E[head[i]^1].vis1=true;
		}
		while(!q2.empty()){
			swap(q1,q2);
			while(!q1.empty()){
				vector<int> tmp=q1.top().vec;
				int id=q1.top().id;
				q1.pop();
				if(tmp!=lst) rk++,lst=tmp;
				E[id].rk=rk;
				cd[E[id].u]++;
				if(cd[E[id].u]==G[E[id].u].size()-1){
					vector<int> vec;
					int idx=INF; 
					for(int i=head[E[id].u];i>=0;i=E[i].nxt){
						if(E[i].rk) vec.push_back(E[i].rk);
						else idx=i^1;
					}
					sort(vec.begin(),vec.end());
					E[idx].vis1=true;
					q2.push({vec,idx});
				}
				else{
					for(int i=head[E[id].u];i>=0;i=E[i].nxt){
						if(E[i^1].vis1) continue;
						vector<int> vec;
						for(int j=head[E[id].u];j>=0;j=E[j].nxt){
							if(i==j) continue;
							vec.push_back(E[j].rk);
						}
						sort(vec.begin(),vec.end());
						E[i^1].vis1=true;
						q2.push({vec,i^1});
					}
				}
			}
		}
		for(int i=0,s,t,ox,oy,r;i<m;i++){
			cin>>s>>t>>ox>>oy>>r;
			Q[s].push_back({t,r,i});
//			for(int u=s;u<=(ox?t:s);u++){
//				for(int v=(oy?s:t);v<=t;v++){
//					Q[u].push_back({v,r,i});
//				}
//			}
		}
//		cout<<"in"<<endl;
		dfs2(1,-1);
		int root=1;
		while(cur[root]!=-1){
//			cout<<"root"<<root<<endl;
			for(int i=0;i<Q[root].size();i++){
//				cout<<Q[root][i].t<<" "<<now[Q[root][i].t]<<" "<<Q[root][i].id<<endl;
				if(Q[root][i].t==root) ans[Q[root][i].id]++;
				else if(n-query(now[Q[root][i].t])+1<=Q[root][i].r) ans[Q[root][i].id]++;
			}
			Q[root].clear();
			int &i=cur[root];
			upd(E[i].rk,-1);
			upd(E[i^1].rk,1);
			now[root]=E[i^1].rk;
			root=E[i].v;
			i=E[i].nxt;
		} 
		for(int i=0;i<m;i++){
			cout<<ans[i]<<"\n";
		}
	}
	return 0;
}

