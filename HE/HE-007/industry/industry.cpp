#include<bits/stdc++.h>
using namespace std;
vector<int>e[100010];
vector<int>ee[100010];
int sz[100010],d[100010];
int ft[100010][20]; 
bool yz[100010];
void dfs(int x,int fa){
	d[x]=d[fa]+1,ft[x][0]=fa;
	bool fl=0;
	for(auto y:e[x]){
		if(y!=fa){
			fl=1;
			dfs(y,x);
			sz[x]+=sz[y];
		}
	}
}
void dfs2(int x,int fa){
	d[x]=d[fa]+1,ft[x][0]=fa;
	bool fl=0;
	sz[x]=1;
	for(auto y:e[x]){
		if(y!=fa){
			fl=1;
			dfs2(y,x);
			sz[x]+=sz[y];
			for(int j=0;j<ee[y].size();j++){
				ee[x].push_back(ee[y][j]);
			}
			ee[x].push_back(sz[y]);
		}
	}
	if(!fl)yz[x]=1,ee[x].push_back(1);
}
int lca(int x,int y){
	if(d[x]<d[y])swap(x,y);
	int t=d[x]-d[y];
	for(int i=19;i>=0;i--){
		if(t>=(1<<i))t-=(1<<i),x=ft[x][i];
	}
	if(x==y)return x;
	for(int i=19;i>=0;i--){
		if(ft[x][i]!=ft[y][i])x=ft[x][i],y=ft[y][i];
	}
	return ft[x][0];
}
int a[10],b[10];
struct node{
	int x;
	bool vv;
};
node l[2010];
bool cmp(node a,node b){
	int x=a.x,y=b.x;
	if(sz[x]!=sz[y])return sz[x]>sz[y];
	if(yz[x]!=yz[y])return yz[x]<yz[y];
	if(yz[x])return a.vv>b.vv;
	for(int i=0;i<ee[x].size();i++){
		if(ee[x][i]!=ee[y][i])return ee[x][i]>ee[y][i];
	}
	return a.vv>b.vv;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int _,n,m,s,t,ox,oy,r,w=0,w2=0;
	cin>>_>>n;
	for(int i=1;i<n;i++){
		cin>>s>>t;
		e[s].push_back(t);
		e[t].push_back(s);
		if(i==1)w=s,w2=t;
		if(i==2){
			if(w2==s||w2==t)w=w2;
		}
	}
	dfs(w,0);
	for(int j=1;j<20;j++){
		for(int i=1;i<=n;i++){
			ft[i][j]=ft[ft[i][j-1]][j-1];
		}
	}
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(_==1){
			int ct=0,cn=0;
			if(!ox)a[++ct]=s;
			else{
				if(s==t)a[++ct]=s;
				else if(s==w||t==w)a[++ct]=s,a[++ct]=t;
				else a[++ct]=s,a[++ct]=t,a[++ct]=w;
			}
			if(!oy)b[++cn]=t;
			else{
				if(s==t)b[++cn]=s;
				else if(s==w||t==w)b[++cn]=s,b[++cn]=t;
				else b[++cn]=s,b[++cn]=t,b[++cn]=w;
			}
			int ans=0;
			for(int i=1;i<=ct;i++){
				int x=a[i];
				for(int j=1;j<=cn;j++){
					int y=b[j];
					if(x==w){
						if(x==y)ans++;
						else{
							if(r>1)ans++;
						}
					}else{
						if(x==y)ans++;
						else if(y==w){
							if(r>1)ans++;
						}else{
							if(r>2)ans++;
						}
					}
				}
			}
			cout<<ans<<"\n";
			continue;
		}else if(_==2){
			if(!ox){
				if(oy||s==t)cout<<"1\n";
				else cout<<"0\n";
			}else{
				if(!oy)cout<<"1\n";
				else{
					int p=lca(s,t);
					int dis=d[s]+d[t]-2*d[p]+1;
					cout<<dis<<"\n";
				}
			}
			continue;
		}
		for(int i=1;i<=n;i++)ee[i].clear(),sz[i]=0;
		dfs2(s,0);
		for(int i=1;i<=n;i++)sort(ee[i].begin(),ee[i].end());
		for(int i=1;i<=n;i++)l[i].x=i,l[i].vv=0;
		l[t].vv=1;
		sort(l+1,l+n+1,cmp);
		int pm;
		for(int i=1;i<=n;i++){
			if(l[i].vv)pm=i;
		}
		cout<<(pm<=r)<<"\n";
	}
	return 0;
}
