#include<bits/stdc++.h>
using namespace std;
int C,n,m,u,v,s,t,ox,oy,r,f[2005][2005];
vector<int> vec[2005];
struct node{
	int id,fa;
	string str;
	vector<string> ves;
}a[2005];
bool vis[2005];
bool cmp(node x,node y){
	for(int i=0;i<min(x.ves.size(),y.ves.size());i++){
		if(x.ves[i]>y.ves[i]) return 1;
		if(y.ves[i]>x.ves[i]) return 0;
	}
	return x.ves.size()>y.ves.size();
}
bool cmp2(string x,string y){
	return x>y;
}
void dfs(int idx){
	a[idx].id=idx;
	a[idx].str="";
	a[idx].ves.clear();
	vis[idx]=1;
	bool flag=1;
	for(int i=0;i<vec[idx].size();i++){
		if(!vis[vec[idx][i]]){
			flag=0;
			a[vec[idx][i]].fa=idx;
			dfs(vec[idx][i]);
		}
	}
	if(flag) a[idx].str="0";
	else{
		sort(a[idx].ves.begin(),a[idx].ves.end(),cmp2);
		for(int i=0;i<a[idx].ves.size();i++){
			a[idx].str=a[idx].str+a[idx].ves[i];
		}
		a[idx].str[0]='{';
		a[idx].str=a[idx].str+'}';
	}
	int i=idx;
	while(a[i].fa!=0){
		a[a[i].fa].ves.push_back(","+a[idx].str);
		i=a[i].fa;
	}
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>C>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	for(int root=1;root<=n;root++){
		memset(vis,0,sizeof vis);
		a[root].fa=0;
		dfs(root);
		sort(a+1,a+n+1,cmp);
		int now=0;
		for(int i=1;i<=n;i++){
			if(a[i].str!=a[i-1].str) now++;
			f[root][a[i].id]=now;
		}
	}
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(f[s][t]<=r) cout<<"1\n";
		else cout<<"0\n";
	}
	return 0;
}
