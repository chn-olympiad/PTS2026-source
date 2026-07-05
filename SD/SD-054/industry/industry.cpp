#include<bits/stdc++.h>
using namespace std;
const int N=200005;
vector<int>a[N]; 
int cas,q,p[N],rnk[N],n;
bool cmp(int x,int y){
	if(x==0)return 0;
	if(y==0)return 1;
	for(int i=0;i<min(a[x].size(),a[y].size());i++){
		if(a[x][i]==0){
			if(a[y][i]!=0)return 0;
			else continue;
		}
		if(a[y][i]==0){
			return 1;
		}
		if(a[a[x][i]]==a[a[y][i]])continue;
		else {
			return cmp(a[x][i],a[y][i]);
		}
	}
	if(a[x].size()>a[y].size())return 0;
	else return 1;
}
struct node{
	int u,v,nxt;
}e[N<<1];
int head[N],cnt,dep[N],f[N][25];
void add(int u,int v){
	e[++cnt].u=u;
	e[cnt].v=v;
	e[cnt].nxt=head[u];
	head[u]=cnt;
}
void dfs2(int now,int fa){
	dep[now]=dep[fa]+1;
	f[now][0]=fa;
	for(int i=head[now],v;i;i=e[i].nxt){
		v=e[i].v;
		if(v==fa)continue;
		dfs2(v,now);
	}
	
}
void dfs(int now,int fa){
	int son=0;
	dep[now]=dep[fa]+1;
	f[now][0]=fa;
	for(int i=head[now],v;i;i=e[i].nxt){
		v=e[i].v;
		if(v==fa)continue;
		dfs(v,now);
		son++;
		a[now].push_back(v);
	}
	if(son==0){
		a[now].push_back(0);
	}
	else sort(a[now].begin(),a[now].end(),cmp);
}
void ini(){
	for(int j=1;j<=19;j++){
		for(int i=1;i<=n;i++){
			f[i][j]=f[f[i][j-1]][j-1];
		}
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	for(int i=19;i>=0;i--){
		if(dep[f[u][i]]>=dep[v]){
			
			u=f[u][i];
		}
	}
	if(u==v)return u;
	for(int i=19;i>=0;i--){
		if(f[u][i]!=f[v][i]){
			u=f[u][i];
			v=f[v][i];
		}
	}
	return f[u][0];
}
int du[N],rt;
vector<int>a1,a2;
void solve(){
	
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		du[u]++;du[v]++;
	}
	for(int i=1;i<=n;i++){
		if(du[i]==n-1){
			rt=i; 
		}
	}
	cin>>q;
	for(int s,t,o1,o2,r;q;q--){
		cin>>s>>t>>o1>>o2>>r;
		a1.clear();a2.clear();
		if(o1==1){
			if(s!=rt&&t!=rt){
				if(s!=t){
					a1.push_back(s);a1.push_back(t);a1.push_back(rt);
				}
				else a1.push_back(s);
			}
			if(s==rt&&t==rt)a1.push_back(s);
			if(s==rt&&t!=rt){
				a1.push_back(s);a1.push_back(t);
			}
			if(s!=rt&&t==rt){
				a1.push_back(s);a1.push_back(t);
			}
		}
		else a1.push_back(s);
		if(o2==1){
			if(s!=rt&&t!=rt){
				if(s!=t){
					a2.push_back(s);a2.push_back(t);a2.push_back(rt);
				}
				else a2.push_back(s);
			}
			if(s==rt&&t==rt)a2.push_back(s);
			if(s==rt&&t!=rt){
				a2.push_back(s);a2.push_back(t);
			}
			if(s!=rt&&t==rt){
				a2.push_back(s);a2.push_back(t);
			}
		}
		else a2.push_back(t);
		int ans=0;
		for(int i=0;i<a1.size();i++){
			int x=a1[i];
			for(int j=0;j<a2.size();j++){
				int y=a2[j];
				if(x==rt){
					if(y==rt){
						if(r>=1)ans++;
					}
					else if(r>=2)ans++;
				}
				else {
					if(y==rt){
						if(r>=2)ans++;
					}
					else {
						if(x==y){
							if(r>=1)ans++;
						}
						else if(r>=3)ans++;
					}
				}
			}
		}
		cout<<ans<<'\n';
	}
}
void solve2(){
	cin>>q;
	dfs(1,0);ini();
	for(int s,t,o1,o2,r;q;q--){
		cin>>s>>t>>o1>>o2>>r;
		if(o1==0&&o2==0){
			if(s==t)cout<<"1\n";
			else cout<<"0\n";
		}
		else if(o1+o2==1){
			cout<<"1\n";
		}
		else{
			int lc=lca(s,t);
			cout<<dep[s]+dep[t]-2*dep[lc]+1<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>cas>>n;
	if(cas==1){
		solve();
		return 0;
	}
	
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v);add(v,u);
		p[i]=i;
	}
	if(cas==2){
		solve2();
		return 0;
	}
	p[n]=n;
	cin>>q;
	for(int s,t,o,r;q;q--){
		cin>>s>>t>>o>>o>>r;
		for(int i=1;i<=n;i++){
			a[i].clear();
		} 
		dfs(s,0);
		sort(p+1,p+n+1,cmp);
		for(int i=1;i<=n;i++){
			if(i!=1&&a[p[i]]==a[p[i-1]])rnk[p[i]]=rnk[p[i-1]];
			else rnk[p[i]]=i;
		}
		if(rnk[t]<=r)cout<<"1\n";
		else cout<<"0\n";
	}
	return 0;
}

