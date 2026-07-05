#include<bits/stdc++.h>
#define pair pair<int,int>
#define x first
#define y second
#define int long long
using namespace std;
int id,n,m,fa[100005][20],vis[100005],sh[100005],zh[100005],d[12],r[12];
vector<int> a[100005];
priority_queue<pair> q;
void dfs(int x){
	vis[x]=1;
	for(int i:a[x]){
		if(vis[i]==1){
			continue;
		}
		fa[i][0]=x;
		sh[i]=sh[x]+1;
		dfs(i);
	}
}
int qiu(int x,int y){
	if(sh[x]<sh[y]){
		swap(x,y);
	}
	int ans=0,o=sh[x]-sh[y];
	for(int i=19;i>=0;i--){
		if(o<(1<<i)){
			continue;
		}
		x=fa[x][i];
		o-=(1<<i);
		ans+=(1<<i);
	}
	if(x==y){
		return ans+1;
	}
	for(int i=19;i>=0;i--){
		if(fa[x][i]==fa[y][i]){
			continue;
		}
		x=fa[x][i];
		y=fa[y][i];
		ans+=2*(1<<i);
	}
	return ans+3;
}
int f(int x,int y,int root){
	int w=1e9;
	if(x==root){
		if(y==root){
			w=1;
		}
		else{
			w=2;
		}
	}
	else{
		if(y==x){
			w=1;
		}
		else if(y==root){
			w=2;
		}
		else{
			w=3;
		}
	}
	return w;
}
void q1(){
	int root,t1,t2,h[12],g[12];
	for(int i=1;i<=n;i++){
		if(a[i].size()!=1){
			root=i;
			break;
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,u,v,r,ans=0;
		cin>>s>>t>>u>>v>>r;
		if(u==0){
			t1=1;
			h[1]=s;
		}
		else{
			if(t==s){
				t1=1;
				h[1]=s;
			}
			else{
				t1=1;
				h[1]=root;
				if(s!=root){
					t1++;
					h[t1]=s;
				}
				if(t!=root){
					t1++;
					h[t1]=t;
				}				
			}
		}
		if(v==0){
			t2=1;
			g[1]=t;
		}
		else{
			if(t==s){
				t2=1;
				g[1]=s;
			}
			else{
				t2=1;
				g[1]=root;
				if(s!=root){
					t2++;
					g[t2]=s;
				}
				if(t!=root){
					t2++;
					g[t2]=t;
				}				
			}
		}
		for(int j=1;j<=t1;j++){
			for(int k=1;k<=t2;k++){
				if(f(h[j],g[k],root)<=r){
					ans++;
				}
			}
		}
		cout<<ans<<endl;
	}
}
void dfs1(int x){
	vis[x]=1;
	for(int i:a[x]){
		if(vis[i]==1){
			continue;
		}
		r[x]++;
		fa[i][0]=x;
		dfs1(i);
	}
}
void q2(){
	d[1]=1;
	for(int i=2;i<=n;i++){
		d[i]=d[i-1]*12;
	}	
	int wc[12];
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,u,v,l,ans=0;
		cin>>s>>t>>u>>v>>l;
		for(int j=1;j<=n;j++){
			zh[j]=0;
			vis[j]=0;
			r[j]=0;
			wc[j]=0;
		}
		dfs1(s);
		for(int j=1;j<=n;j++){
			if(r[j]==0){
				q.push({0,j});
			}
		}
		int tot=0,la=-1;
		while(!q.empty()){
			pair x=q.top();
			q.pop();
			x.x*=-1;
			if(x.x!=la){
				tot++;
				la=x.x;
			}			
			wc[x.y]=tot;
			if(x.y==s){
				continue;
			}
			r[fa[x.y][0]]--;
			zh[fa[x.y][0]]+=d[tot];
			if(r[fa[x.y][0]]==0){
				q.push({-zh[fa[x.y][0]],fa[x.y][0]});
			}
		}
		int tt=1;
		for(int j=1;j<=n;j++){
			if(wc[j]>wc[t]){
				tt++;
			}
		}
		if(tt<=l){
			cout<<1<<endl;
		}
		else{
			cout<<0<<endl;
		}
	}

}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>id>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
	}
	if(id==1){
		q1();
		return 0;
	}
	if(5<=id&&id<=6){
		q2();
		return 0;
	}
	dfs(1);
	for(int i=1;i<20;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,u,v,r;
		cin>>s>>t>>u>>v>>r;
		if(r==1){
			if(u==0&&v==0){
				if(s==t){
					cout<<1<<endl;
				}
				else{
					cout<<0<<endl;
				}
			}
			else if(u==0&&v==1){
				cout<<1<<endl;
			}
			else if(u==1&&v==0){
				cout<<1<<endl;
			}
			else{
				cout<<qiu(s,t)<<endl;
			}
		}
	}
}
