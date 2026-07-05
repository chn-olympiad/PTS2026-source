#include<bits/stdc++.h>
using namespace std;using ll=long long;const int base=13331,N=2e3+2;
vector<int> v[N];int n,rk[N][N];
vector<int> son[N];vector<ll> H[N];ll hsh[N];int Fa[N],dep[N],deg[N];
bool leaf[N];vector<int> nd[N];int cnt;
inline void clear(){
	for(int i=1;i<=n;i++)son[i].clear(),H[i].clear(),
		hsh[i]=Fa[i]=dep[i]=deg[i]=leaf[i]=0,nd[i].clear();
	cnt=0;
}
inline void dfs(int x,int fa){
	Fa[x]=fa,leaf[x]=(!(v[x].size()-(fa>0))),dep[x]=dep[fa]+1;vector<ll> hval;
	for(int t:v[x])if(t!=fa)dfs(t,x),hval.emplace_back(hsh[t]),deg[x]++;
	sort(hval.begin(),hval.end());ll now=0;
	for(ll x:hval)now=now*base+x;
	hsh[x]=now;
}
inline bool eq(int a,int b){return ((H[a].size()==H[b].size())&&(H[a].empty()||H[a].back()==H[b].back()));}
inline bool les(int x,int y){
	if(eq(x,y))return 0;
	int R=min(H[x].size(),H[y].size()),l=0,r=R;
	while(l<r){int mid=(l+r)>>1;(H[x][mid]!=H[y][mid]?r=mid:l=mid+1);}
	if(l==R)return H[x].size()<H[y].size();
	else return les(son[x][l],son[y][l]);
}
struct Node{
	int x;
	Node(){}
	Node(int _x):x(_x){}
	inline friend bool operator <(const Node a,const Node b){return les(a.x,b.x);}
	inline friend bool operator >(const Node a,const Node b){return !les(a.x,b.x);}
};priority_queue<Node,vector<Node>,greater<Node> > pq;
inline void solve(int rt){
	for(int i=1;i<=n;i++)if(leaf[i])pq.emplace(Node{i});
	while(!pq.empty()){
		int x=pq.top().x;pq.pop();
		cnt++,nd[cnt].emplace_back(x);
		while(!pq.empty()&&eq(pq.top().x,x))nd[cnt].emplace_back(pq.top().x),pq.pop();
		for(int x:nd[cnt]){
			deg[Fa[x]]--;
			if(!deg[Fa[x]]){
				x=Fa[x];
				for(int t:v[x])if(t!=Fa[x]){
					son[x].emplace_back(t);
					for(int w:son[t])son[x].emplace_back(w);
				}
				sort(son[x].begin(),son[x].end(),les),reverse(son[x].begin(),son[x].end());
				int m=son[x].size();H[x].resize(m),H[x][0]=hsh[son[x][0]];
				for(int i=1;i<m;i++)H[x][i]=H[x][i-1]*base+hsh[son[x][i]];
				pq.emplace(Node{x});
			}
		}
	}
	int now=1;
	for(int i=cnt;i>=1;i--){
		for(int j:nd[i])rk[rt][j]=now;
		now+=nd[i].size();
	}
	while(!pq.empty())pq.pop();
}
int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int _C;cin>>_C>>n;
	for(int i=1,x,y;i<n;i++)cin>>x>>y,v[x].emplace_back(y),v[y].emplace_back(x);
	for(int i=1;i<=n;i++)clear(),dfs(i,0),solve(i);
	int q;cin>>q;
	while(q--){int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r,cout<<(rk[s][t]<=r)<<"\n";}
	return 0;
}