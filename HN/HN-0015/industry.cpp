#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,n,q,dp[1000005][21],dep[1000005],dis[1000005];
vector<int> v[1000005];
void pre(int cur,int fa){
	dep[cur]=dep[fa]+1,dp[cur][0]=fa;
	for(int i=1; i<=20; i++) dp[cur][i]=dp[dp[cur][i-1]][i-1];
	for(int nxt:v[cur]) if(nxt!=fa) pre(nxt,cur);
	return;
}
int LCA(int x,int y){
	if(dep[x]>dep[y]) swap(x,y);
	for(int i=20; i>=0; i--) if(dep[x]<=dep[dp[y][i]]) y=dp[y][i];
	if(x==y) return x;
	for(int i=20; i>=0; i--) if(dp[x][i]!=dp[y][i]) x=dp[x][i],y=dp[y][i];
	return dp[x][0];
}
vector<int> help(int x,int y){
	int lxy=LCA(x,y);
	vector<int> v;
	while(x!=lxy) v.push_back(x),x=dp[x][0];
	while(y!=lxy) v.push_back(y),y=dp[y][0];
	v.push_back(lxy);
	return v;
}
int dist(int x,int y){
	int lxy=LCA(x,y);
	return dep[x]+dep[y]-dep[lxy]-dep[dp[lxy][0]];
}
int vis[105][105];
int dq[1000005],head,tail,f[1000005];
vector<int> v1,v2,vx,vy;
int fa[1000005],in[1000005];
void previs(int cur,int fa){
	::fa[cur]=fa,in[fa]++;
	if(v[cur].size()==1&&fa||!v[cur].size()) dq[++tail]=cur;
	for(int nxt:v[cur]) if(nxt!=fa) previs(nxt,cur);
	return;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1,x,y; i<n; i++) cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
	pre(1,0);
	cin>>q;
	if(c==1){
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> v1,v2;
			if(!ox) v1.push_back(s);else v1=help(s,t);
			if(!oy) v2.push_back(t);else v2=help(s,t);
			int ans=0;
			for(int x:v1) for(int y:v2){
				int dis=0;
				if(x==y) dis=1;
				else{
					if(v[x].size()>1) dis=2;
					else{
						for(int k:v[x]) if(k==y) dis=2;
						if(!dis) dis=3;
					}
				}
				if(dis<=r) ans++;
			}
			cout<<ans<<'\n';
		}
	}
	else if(c==2){
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy) cout<<(s==t)<<'\n';
			else if(ox&&!oy||oy&&!ox) cout<<"1\n";
			else cout<<dist(s,t)<<'\n';
		}
	}
   else if(c==5||c==6){
	   while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vx.clear(),vy.clear();
			if(!ox) vx.push_back(s);else vx=help(s,t);
			if(!oy) vy.push_back(t);else vy=help(s,t);
			int ans=0;
			for(int x:vx){
				head=1,tail=0;
				for(int i=1; i<=n; i++) for(int j=1; j<=n; j++) vis[i][j]=-2;
				for(int i=1; i<=n; i++) vis[i][i]=0,f[i]=0,fa[i]=0;
				previs(x,0);
				for(int i=head; i<=tail; i++) f[dq[i]]=1;
				for(int i=head; i<=tail; i++) for(int j=i+1; j<=tail; j++) vis[dq[i]][dq[j]]=vis[dq[j]][dq[i]]=0;
				for(int i=head; i<=tail; i++){
					int nxt=fa[dq[i]];
					if(!nxt) continue;
					in[nxt]--;
					if(in[nxt]) continue;
					for(int id=head; id<=tail; id++){
						for(int j=head; j<=tail; j++){
							v1.clear(),v2.clear();
							for(int x:v[nxt]) if(x!=fa[nxt]) v1.push_back(x);
							for(int x:v[dq[j]]) if(x!=fa[dq[j]]) v2.push_back(x);
							for(int L=1; L<=v1.size(); L++) for(int i=0; i+1<v1.size(); i++) if(vis[v1[i]][v1[i+1]]==-1) swap(v1[i],v1[i+1]);
							for(int L=1; L<=v2.size(); L++) for(int i=0; i+1<v2.size(); i++) if(vis[v2[i]][v2[i+1]]==-1) swap(v2[i],v2[i+1]);
							bool nwf=false;
							for(int L=0; L<min(v1.size(),v2.size()); L++){
								if(vis[v1[L]][v2[L]]==0) continue;
								nwf=true;
								vis[nxt][dq[j]]=vis[v1[L]][v2[L]],vis[dq[j]][nxt]=-vis[nxt][dq[j]];
								break;
							}
							if(!nwf){
								if(v1.size()==v2.size()) vis[nxt][dq[j]]=vis[dq[j]][nxt]=0;
								else if(v1.size()>v2.size()) vis[nxt][dq[j]]=1,vis[dq[j]][nxt]=-1;
								else vis[nxt][dq[j]]=-1,vis[dq[j]][nxt]=1;
							}
						}
					}
					dq[++tail]=nxt;f[nxt]=true;
				}
				for(int y:vy){
					int s=1;
					for(int z=1; z<=n; z++) if(vis[z][y]==1) s++;
					ans+=(s<=r);
				}
			}
			cout<<ans<<'\n';
	   }
   } 
	return 0;
}