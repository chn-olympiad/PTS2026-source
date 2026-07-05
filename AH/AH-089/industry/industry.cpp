#include <bits/stdc++.h>
#define int long long
using namespace std;
int C,n,m;
vector<int> k[100005];
int a[100005],b[2005],f[2005][2005];
bool vis[2005];
int k2[100005];
int dfs(int x){
	vis[x]=1;
	int s=1;
	for(int i=0;i<(int)k[x].size();i++)if(!vis[k[x][i]])s+=dfs(k[x][i]),k2[k[x][i]]=i;
	a[x]=s;
	b[s]++;
	return s;
}
void work(){
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		k[x].push_back(y);
		k[y].push_back(x);
	}
	for(int i=1;i<=n;i++){
		memset(vis,0,sizeof vis);
		memset(b,0,sizeof b);
		dfs(i);
		for(int j=1;j<=n;j++)b[j]+=b[j-1];
		for(int j=1;j<=n;j++)f[i][j]=(n-b[a[j]])+1;
	}
	cin>>m;
	while(m--){
		int x,y,bb1,bb2,z;
		cin>>x>>y>>bb1>>bb2>>z;
		if(f[x][y]<=z)cout<<"1\n";
		else cout<<"0\n";
	}
}
void work2(){
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		a[x]++,a[y]++;
	}
	int s=0;
	for(int i=1;i<=n;i++)if(a[i]==n-1)s=i;
	cin>>m;
	while(m--){
		int x,y,q,p,z;
		cin>>x>>y>>q>>p>>z;
		if(q==1&&p==1&&x!=s&&y!=s){
			if(z==1)cout<<"3\n";
			if(z==2)cout<<"7\n";
			if(z>2)cout<<"9\n";
		}
		else if(q==0&&p==0&&x!=s&&y!=s){
			if(z<=2)cout<<"0\n";
			else cout<<"1\n";
		}
		else if(q==0&&p==1&&x!=s&&y!=s){
			if(z==1)cout<<"1\n";
			if(z==2)cout<<"2\n";
			if(z>2)cout<<"3\n";
		}
		else if(q==1&&p==0&&x!=s&&y!=s){
			if(z==1)cout<<"1\n";
			if(z==2)cout<<"2\n";
			if(z>2)cout<<"3\n";
		}
//-----------------------------------------------------------------------------
		else if(q==1&&p==1&&((x==s&&y!=s)||(x!=s&&y==s))){
			if(z==1)cout<<"2\n";
			else cout<<"4\n";
		}
		else if(q==0&&p==0&&((x==s&&y!=s)||(x!=s&&y==s))){
			if(z==1)cout<<"0\n";
			else cout<<"1\n";
		}
		else if(q==0&&p==1&&((x==s&&y!=s)||(x!=s&&y==s))){
			if(z==1)cout<<"1\n";
			else cout<<"2\n";
		}
		else if(q==1&&p==0&&((x==s&&y!=s)||(x!=s&&y==s))){
			if(z==1)cout<<"1\n";
			else cout<<"2\n";
		}
		else if(x==y){
			cout<<"1\n";
		}
		else cout<<"\n";
	}
	
}
void dfs2(int x,int fa,int s){
	a[x]=s;
	for(int i=0;i<(int)k[x].size();i++)if(k[x][i]!=fa)dfs2(k[x][i],x,s+1),k2[k[x][i]]=x;
	return;
}
int find(int x,int y){
	int ans=0;
	while(a[x]>a[y])ans++,x=k2[x];
	while(a[x]<a[y])ans++,y=k2[y];
	while(x!=y){
		x=k2[x];
		y=k2[y];
		ans+=2;
	}
	return ans+1;
}
void work3(){
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		k[x].push_back(y);
		k[y].push_back(x);
	}
	dfs2(1,0,1);
	cin>>m;
	while(m--){
		int x,y,q,p,z;
		cin>>x>>y>>q>>p>>z;
		if(q==0&&p==0&&x!=y)cout<<"0\n";
		else if((q==0||p==0)||(q==0&&p==0&&x==y))cout<<"1\n";
		else cout<<find(x,y)<<"\n";
	}
}
void work4(){
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		k[x].push_back(y);
		k[y].push_back(x);
	}
	dfs2(1,0,1);
	cin>>m;
	while(m--){
		int x,y,q,p,z;
		cin>>x>>y>>q>>p>>z;
		int k=find(x,y)-1;
		if(k<z)cout<<"1\n";
		else cout<<"0\n";
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(NULL);cin.tie(NULL);cout.tie(NULL);
	cin>>C;
	if(C>=5&&C<=8)work();
	else if(C==1)work2();
	else if(C==2)work3();
	else work();
	return 0;
}
/*
6
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

 */
