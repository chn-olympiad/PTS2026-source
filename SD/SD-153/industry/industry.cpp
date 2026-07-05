#include<bits/stdc++.h>
using namespace std;
int d[200010],rt,n,m,r;
int sol(int x,int y){
	int cnt=0;
	if(x==y)cnt=1;
	else if(x==rt){
		cnt=2;
	}else if(y==rt){
		cnt=2;
	}else{
		cnt=3;
	}
	return cnt<=r;
}
int dep[200010];
int rk[2010][2010],mx[2010],f[2010][2010],fa[2010];
int h[200010],to[400010],nxt[400010],id;
int ff[200010][30];
void add(int i,int j){
	to[id]=j;
	nxt[id]=h[i];
	h[i]=id++;
}
void dfs(int i,int f){
	dep[i]=dep[f]+1;
	fa[i]=f;
	mx[i]=0;
	for(int j=h[i];j!=-1;j=nxt[j]){
		if(to[j]!=f){
			dfs(to[j],i);
			mx[i]=max(mx[i],max(mx[to[j]],to[j]));
		}
	}
}
void dfs1(int i,int f){
	dep[i]=dep[f]+1;
	ff[i][0]=f;
	for(int j=1;j<=20;j++)ff[i][j]=ff[ff[i][j-1]][j-1];
	for(int j=h[i];j!=-1;j=nxt[j]){
		if(to[j]!=f)dfs1(to[j],i);
	}
}
int lca(int i,int j){
	if(dep[i]<dep[j])swap(i,j);
	int d=dep[i]-dep[j],u=20;
	while(u>=0){
		if(d>=(1<<u))d-=1<<u,i=ff[i][u];
		u--;
	}
	if(i==j)return i;
	u=20;
	while(u>=0){
		if(ff[i][u]!=ff[j][u])i=ff[i][u],j=ff[j][u];
		u--;
	}
	return ff[i][0];
}
bool cmp(int i,int j){
	if(mx[i]!=mx[j])return mx[i]>mx[j];
	else return dep[i]<dep[j];
}
vector<int>num;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	if(c==1){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			d[u]++,d[v]++;
		}
		for(int i=1;i<=n;i++)if(d[i]==n-1)rt=i;
		cin>>m;
		for(int i=1;i<=m;i++){
			int s,t,ox,oy;
			cin>>s>>t>>ox>>oy>>r;
			if(s==rt||t==rt){
				if(t==rt&&s==rt)cout<<sol(s,t)<<endl;
				else{
					if(ox&&oy)cout<<sol(s,t)+sol(s,s)+sol(t,s)+sol(t,t)<<endl;
					else if(ox)cout<<sol(s,t)+sol(t,t)<<endl;
					else if(oy)cout<<sol(s,s)+sol(s,t)<<endl;
					else cout<<sol(s,t)<<endl;
				}
			}else{
				if(ox&&oy)cout<<sol(s,s)+sol(s,t)+sol(s,rt)+sol(rt,s)+sol(rt,t)+sol(rt,rt)+sol(t,s)+sol(t,t)+sol(t,rt)<<endl;
				else if(ox)cout<<sol(s,t)+sol(rt,t)+sol(t,t)<<endl;
				else if(oy)cout<<sol(s,s)+sol(s,rt)+sol(s,t)<<endl;
				else cout<<sol(s,t)<<endl;
			}
		}
	}else if(c==2){
		memset(h,-1,sizeof(h));
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
			d[u]++,d[v]++;
		}
		dfs1(1,0);
		cin>>m;
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy)cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<endl;
			else if(s==t||ox||oy)cout<<1<<endl;
			else cout<<0<<endl;
		}
	}else{
		memset(h,-1,sizeof(h));
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
			d[u]++,d[v]++;
		}
		for(int i=1;i<=n;i++){
			dfs(i,0);
			for(int j=1;j<=n;j++)f[i][j]=j;
			sort(f[i]+1,f[i]+n+1,cmp);
			int cnt=0;
			for(int j=1;j<=n;j++)if(d[j]!=1||i==j)cnt++;
			for(int j=1;j<=n;j++)rk[i][f[i][j]]=min(j,cnt+1);
		}
		int m;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(rk[s][t]<=r)cout<<1<<endl;
			else cout<<0<<endl;
		}
	}
	return 0;
}

