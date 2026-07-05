#include<bits/stdc++.h>
using namespace std;
int n,rt,f[3004][3005]; 
string s[3004][3004];
vector<int>g[100007];
bool cmp(string a,string b){
	return a>b;
}
void dfs(int u,int f){
	vector<string>vec;
	int fla=0;
	for(auto v:g[u]){
		if(v==f)continue;
		dfs(v,u);
		fla=1;
		vec.push_back(s[rt][v]);
	}
	if(fla==0){
		s[rt][u]="0";
		return ;
	}
	sort(vec.begin(),vec.end(),cmp);
	s[rt][u]="1";
	for(auto e:vec)s[rt][u]+=e;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	} 
	for(rt=1;rt<=n;rt++){
		dfs(rt,0);
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
		//	if(i==8)cout<<s[i][j]<<"\n";
			f[i][j]=1;
			for(int k=1;k<=n;k++){
				if(j==k)continue;
				f[i][j]+=(s[i][k]>s[i][j]);
			}
		}
	}
	int q;
	cin>>q;
	while(q--){
		int x,y,a,b,r;
		cin>>x>>y>>a>>b>>r;
		cout<<(f[x][y]<=r)<<"\n";
	}
	return 0;
}
