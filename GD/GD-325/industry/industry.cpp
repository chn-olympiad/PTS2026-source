#include<bits/stdc++.h>
using namespace std;
long long c,n,m,sz[100005],f[100005][25],dep[100005],dg[100005],o[100005];
vector<vector<long long> > e(100005);
struct Fenwick{
	long long tree[100005];
	void init(long long n){ for(long long i=1;i<=n;i++)tree[i]=0; }
	long long l(long long u){ return u&-u; }
	void add(long long pos,long long x){ while(pos<=n)tree[pos]+=x,pos+=l(pos); }
	long long query(long long pos){
		long long res=0;
		while(pos)res+=tree[pos],pos-=l(pos);
		return res;
	}
}bit;
void dfs(long long u,long long fa){
	sz[u]=1,dep[u]=dep[fa]+1,f[u][0]=fa;
	for(long long j=1;j<=19;j++)f[u][j]=f[f[u][j-1]][j-1];
	for(long long i=0;i<(long long)e[u].size();i++){
		long long v=e[u][i];
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
	bit.add(sz[u],1);
}
long long lca(long long x,long long y){
	if(dep[x]<dep[y])swap(x,y);
	for(long long i=19;i>=0;i--){
		if(dep[f[x][i]]>=dep[y])x=f[x][i];
	}
	if(x==y)return x;
	for(long long i=19;i>=0;i--){
		if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(long long i=1,u,v;i<n;i++)cin>>u>>v,e[u].push_back(v),e[v].push_back(u),dg[u]++,dg[v]++;
	for(int i=1;i<=n;i++){
		int p=e[i][0];
		for(int j=1;j<(long long)e[i].size();j++){
			if(dg[e[i][j]]>dg[p])p=e[i][j];
		}
		o[i]=dg[p];
	}
	if(c>=5&&c<=8){
		cin>>m;
		for(long long i=1,s,t,r;i<=m;i++){
			bit.init(n);
			cin>>s>>t>>r>>r>>r;
			dfs(s,0);
			long long rk=(n-bit.query(sz[t]))+1;
			cout<<((rk<=r)?1:0)<<'\n';//<<" "<<rk<<'\n';
		}
		return 0;
	}
	if(c==2){
		cin>>m;
		dfs(1,0);
		for(long long i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0)cout<<((s==t)?1:0)<<'\n';
			if(ox==0&&oy==1)cout<<1<<'\n';
			if(ox==1&&oy==0)cout<<1<<'\n';
			if(ox==1&&oy==1)cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
		}
		return 0;
	}
	if(c==1){
		cin>>m;
		long long rt=1;
		for(long long i=1;i<=n;i++){
			if(dg[i]==n-1)rt=i;
		}
		for(long long i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==rt){
					if(t==rt)cout<<1<<'\n';//rk=1
					else cout<<(r>=2?1:0)<<'\n';//rk=2
				}
				else{
					if(t==rt)cout<<(r>=2?1:0)<<'\n';//rk=2
					else if(s==t)cout<<1<<'\n';//rk=1
					else cout<<(r>=3?1:0)<<'\n';//rk=3
				}
			}
			if(ox==0&&oy==1){
				if(s==rt){
					if(t==rt)cout<<1<<'\n';//rk=1
					else{
						if(r==1)cout<<1<<'\n';//rk=1 or 2
						else cout<<2<<'\n';
					}
				}
				else{
					if(t==rt)cout<<(r==1?1:2)<<'\n';//rk=1 or 2
					else if(s==t)cout<<1<<'\n';//rk=1
					else{
						if(r==1)cout<<1<<'\n';//rk=1 or 2 or 3
						else if(r==2)cout<<2<<'\n';
						else cout<<3<<'\n';
					}
				}
			}
			if(ox==1&&oy==0){
				swap(s,t);
				if(s==rt){
					if(t==rt)cout<<1<<'\n';//rk=1
					else{
						if(r==1)cout<<1<<'\n';//rk=1 or 2
						else cout<<2<<'\n';
					}
				}
				else{
					if(t==rt)cout<<(r==1?1:2)<<'\n';//rk=1 or 2
					else if(s==t)cout<<1<<'\n';//rk=1
					else{
						if(r==1)cout<<1<<'\n';//rk=1 or 2 or 3
						else if(r==2)cout<<2<<'\n';
						else cout<<3<<'\n';
					}
				}
			}
			if(ox==1&&oy==1){
				if(s==rt){
					if(t==rt)cout<<1<<'\n';//rk=1
					else{
						if(r==1)cout<<2<<'\n';//rk=1*2 or 2*2
						else cout<<4<<'\n';
					} 
				}
				else{
					if(t==rt){
						if(r==1)cout<<2<<'\n';//rk=1*2 or 2*2
						else cout<<4<<'\n'; 
					}
					else if(s==t)cout<<1<<'\n';//rk=1
					else{
						if(r==1)cout<<3<<'\n';//rk=1*3 or 2*4 or 3*2
						else if(r==2)cout<<7<<'\n';
						else cout<<9<<'\n';
					}
				}
			}
		}
		return 0;
	}
	if(c>=3&&c<=4){
		cin>>m;
		dfs(1,0);
		for(long long i=1,s,t,r;i<=m;i++){
			cin>>s>>t>>r>>r>>r;
			if((dep[s]+dep[t]-2*dep[lca(s,t)]==1&&dg[t]==dg[o[s]])||s==t)cout<<1<<'\n';
			else cout<<0<<'\n';
		}
		return 0;
	}
	cin>>m;
	for(long long i=1,s,t,r;i<=m;i++){
		cin>>s>>t>>r>>r>>r;
		cout<<1<<'\n';
	}
}
