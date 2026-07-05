#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
mt19937_64 rnd(time(0));
const int N=100005;
const ull c1=rnd(),c2=rnd();
int Tid,n,m,x,y,head[N],tot,ox,oy,r,ans[N];
struct Edge{int nxt,ver;}e[N<<1];
inline void add(int u,int v){e[++tot]={head[u],v},head[u]=tot;}
struct QRY{int x,r,id;};
vector<QRY> v[N];
int fa[N],d[N],deg[N];
void dfs(int x,int fr){
	d[x]=d[fa[x]=fr]+1;
	for(int i=head[x];i;i=e[i].nxt)if(e[i].ver!=fr)	
		dfs(e[i].ver,x);
}
inline ull sft(ull x){x^=x>>7,x^=x<<14,x^=x>>8;return x;}
ull hs[N];map<ull,int> rk;int val[N];
void dfs1(int x,int fr){
	fa[x]=fr,hs[x]=0;
	for(int i=head[x];i;i=e[i].nxt)if(e[i].ver!=fr)
		dfs1(e[i].ver,x),deg[x]++,hs[x]+=sft(hs[e[i].ver]);
	hs[x]=hs[x]*c1+c2;
}
bool cmp(int x,int y){
	vector<int> v1,v2;
	for(int i=head[x];i;i=e[i].nxt)if(e[i].ver!=fa[x])
		v1.emplace_back(rk[hs[e[i].ver]]);
	for(int i=head[y];i;i=e[i].nxt)if(e[i].ver!=fa[y])
		v2.emplace_back(rk[hs[e[i].ver]]);
	sort(v1.begin(),v1.end()),sort(v2.begin(),v2.end());
	int sz=min(v1.size(),v2.size());
	for(int i=0;i<sz;i++)if(v1[i]!=v2[i])
		return v1[i]<v2[i];
	return v1.size()<v2.size();
}
struct Node{
	int x;
	friend bool operator<(Node a,Node b){return cmp(a.x,b.x);}
};
vector<int> getp(int x,int y){
	if(d[x]<d[y])	swap(x,y);
	vector<int> v1,v2;
	while(d[x]>d[y])v1.emplace_back(x),x=fa[x];
	while(x!=y)v1.emplace_back(x),v2.emplace_back(y),x=fa[x],y=fa[y];
	v1.emplace_back(x),reverse(v2.begin(),v2.end());
	for(auto p:v2)	v1.emplace_back(p);
	return v1;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Tid>>n;
	for(int i=1;i<n;i++)	cin>>x>>y,add(x,y),add(y,x);
	cin>>m,dfs(1,0);
	for(int i=1;i<=m;i++){
		cin>>x>>y>>ox>>oy>>r;
		if(ox||oy){
			auto res=getp(x,y);
			if(ox&&oy){for(auto p:res)for(auto q:res)v[p].emplace_back((QRY){q,r,i});}
			else if(ox){for(auto p:res)v[p].emplace_back((QRY){y,r,i});}
			else{for(auto p:res)v[x].emplace_back((QRY){p,r,i});}
		}else	v[x].emplace_back((QRY){y,r,i});
	}
	for(int r=1;r<=n;r++)if(v[r].size()){
		dfs1(r,0),tot=0;rk.clear();
		// priority_queue<Node> q;
		// for(int i=1;i<=n;i++)if(!deg[i])q.push((Node){i});
		set<int> q;
		for(int i=1;i<=n;i++)if(!deg[i])q.insert(i);
		while(!q.empty()){
			int x=(*q.begin());
			for(auto i:q)if(cmp(i,x))x=i;
			q.erase(x);
			// int x=q.top().x;q.pop();
			int f=fa[x];
			// cerr<<x<<' '<<f<<'\n';
			tot++;if(!rk[hs[x]])rk[hs[x]]=tot;
			if(x==r)	break;
			// if(!--deg[f])	q.push({f});
			if(!--deg[f])	q.insert(f);
		}
		vector<int> res;
		for(int i=1;i<=n;i++)res.emplace_back(i);
		sort(res.begin(),res.end(),[&](int x,int y){return rk[hs[x]]>rk[hs[y]];});
		int pre=0;
		for(int l=0,r;l<n;l=r+1){
			r=l;while(r+1<n&&hs[res[r+1]]==hs[res[l]])r++;
			for(int i=l;i<=r;i++)val[res[i]]=pre+1;
			pre+=r-l+1;
		}
		// cerr<<r<<' '<<val[r]<<'\n';
		// for(int i=1;i<=n;i++)cerr<<val[i]<<' ';cerr<<'\n';
		for(auto p:v[r])	ans[p.id]+=(val[p.x]<=p.r);
	}
	for(int i=1;i<=m;i++)	cout<<ans[i]<<'\n';
	return 0;
}
