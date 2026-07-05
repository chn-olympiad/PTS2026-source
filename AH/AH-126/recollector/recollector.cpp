#include<iostream>
#include<vector>
using namespace std;
struct tree{
	int u;
	int v;
}tr[5010];
int a[5050];
int fa[5050];
int vis[5050];
double k[5050];
double ksum[5050];
vector < int > adj[5050];
vector < int > son[5050];
void dfs(int q){
	vis[q]=1;
	int f=1;
	for(int i=1;i<=adj[q].size();i++){
		int v=adj[q][i];
		if(vis[v]!=1){
			f=0;
			son[q].push_back(v);
			fa[v]=q;
			dfs(v);
		}
	}
	if(f==1){
		a[q]=1;
	}
	else{
		for(int i=1;i<=son[q].size();i++){
			a[q]=max(a[q],son[q][i]+1);
		}
	}
	return;
}
void ans(int q){
	int sum=0;
	if(son[q].size()==0){
		return;
	}
	for(int i=1;i<=son[q].size();i++){
		int v=son[q][i];
		sum+=a[v];
	}
	for(int i=1;i<=son[q].size();i++){
		int v=son[q][i];
		k[v]=son[q][i]*1.0/sum;
	}
	for(int i=1;i<=son[q].size();i++){
		int v=son[q][i];
		ans(v);
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t>0){
		t--;
		int n;
		cin>>n;
		int f=1;
		for(int i=1;i<=n;i++){
			cin>>tr[i].u>>tr[i].v;
			int u=tr[i].u;
			int v=tr[i].v;
			adj[v].push_back(v);
			adj[v].push_back(u);
			if(tr[i].u!=i||tr[i].v!=i+1){
				f=0;
			}
		}
		if(f==0){
			cout<<0<<endl;
			continue;
		}
		else{
			dfs(1);
			k[1]=1;
			ans(1);
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
