#include<bits/stdc++.h>
using namespace std;
int n,m;
int f[100005];//f的值 
int s,t,ox,oy,r,c;
int pre[100005];//s->t 的简单路径上每个节点的上个 
vector <int> g[100005];//边 
vector <int> a[100005];//a
vector <int> ch;//ch(s,t)
set <int> son[100005];
int check(int x,int y){//判顺序 
	for(int i=0,j=0;i<a[x].size()&&j<a[y].size();i++,j++){
		if(a[x][i]>a[y][j]) return x;
		else if(a[x][i]<a[y][j]) return y;
	}
	if(a[x].size()>a[y].size()) return x;
	else if(a[x].size()<a[y].size()) return y;
	else{
		if(son[x].size()>son[y].size()) return x;
		else if(son[y].size()>son[x].size()) return y;
		else return -1;
	}
}
bool cmp(int x,int y){//判顺序 
	for(int i=0,j=0;i<a[x].size()&&j<a[y].size();i++,j++){
		if(a[x][i]>a[y][j]) return 1;
		else if(a[x][i]<a[y][j]) return 0;
	}
	if(a[x].size()>a[y].size()) return 1;
	else if(a[x].size()<a[y].size()) return 0;
	else{
		if(son[x].size()>son[y].size()) return 1;
		else if(son[y].size()>son[x].size()) return 0;
		else return 1;
	}
}
int vis[100005];
void get_ch(int s,int t){
	for(int i=1;i<=n;i++ ) vis[i]=0;
	queue <int> q;
	q.push(s);
	vis[s]=1;
	pre[s]=-1;
	while(!q.empty()){
		auto u=q.front();
		q.pop();
		for(int v:g[u]){
			if(!vis[v]){
				vis[v]=1;
				pre[v]=u;
				q.push(v);
			}
		}
	}
	int now=t;
	while(now!=-1){
		ch.push_back(now);
		now=pre[now];
	}
	return ;
}
void dfs(int u,int fa){
	if(g[u].size()==1 && g[u][0]==fa){//叶子 
		a[u].push_back(0);
		return ;
	}
	for(int v:g[u]){//非叶子 
		if(v!=fa){
			dfs(v,u);
			for(auto it:son[v]){
				son[u].insert(it);
			}
			son[u].insert(v);
		}
	}
	for(int it:son[u]){
		for(int val:a[it]){
			a[u].push_back(val);
		} 
	}
	return ;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
	} 
	scanf("%d",&m);
	while(m--){
		int ans=0,cnt=0;	
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		for(int i=1;i<=n;i++){
			a[i].clear();
			f[i]=0;
			son[i].clear();
		}
		ch.clear();//多测清空 
		get_ch(s,t);
		if(r==1){
			if(ox==1){
				ans+=ch.size();
			}
			else if(oy==0&&t==s){
				ans=1;
			}
			else if(oy==1){
				ans=1;
			}
			else ans=0;
			printf("%d\n",ans);
			continue;
		}
		if(ox){
			for(auto root:ch){
				cnt=0;
				for(int i=1;i<=n;i++){
					a[i].clear();
					son[i].clear();
					f[i]=0;
				}
				dfs(root,root);
				vector <int> b;
				for(int i=1;i<=n;i++){
					b.push_back(i);
					sort(a[i].begin(),a[i].end());
				}//默认顺序 
				sort(b.begin(),b.end(),cmp);
				//已排好序,确定f[i]
				f[b[0]]=++cnt; 
				for(int i=1;i<n;i++){
					if(check(b[i-1],b[i])==-1){//并列 
						f[b[i]]=cnt;
					}
					else{
						f[b[i]]=++cnt;
					}
				}
				if(oy){
					for(int it:ch){
						if(f[it]<=r){
							ans++;
						}
					}
				}
				else{
					if(f[t]<=r){
						ans++;
					}
				}
			}
		}
		else{
			dfs(s,s);
			vector <int> b;
			for(int i=1;i<=n;i++){
				b.push_back(i);
				sort(a[i].begin(),a[i].end());
			}//默认顺序 
			sort(b.begin(),b.end(),cmp);
			//已排好序,确定f[i]
			f[b[0]]=++cnt; 
			for(int i=1;i<n;i++){
				if(check(b[i-1],b[i])==-1){//并列 
					f[b[i]]=cnt;
				}
				else{
					f[b[i]]=++cnt;
				}
			}
			if(oy){
				for(int it:ch){
					if(f[it]<=r){
						ans++;
					}
				}
			}
			else{
				if(f[t]<=r){
					ans++;
				}
			}
		}
		printf("%d\n",ans);
	} 
	return 0;
}

