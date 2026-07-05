#include<bits/stdc++.h>
using namespace std;
const int p=998244353;
long long t,n,u,v,k[5001],d[5001];
vector<long long>e[5001],a[5001],b[5001];
long long qp(long long a,int b){
	if(b==0){
		return 1;
	}
	if(b==1){
		return a;
	}
	long long o=qp(a,b/2);
	o*=o;
	o%=p;
	if(b&1){
		o*=a;
		o%=p;
	}
	return o;
}
void dfs(int x,int f){
	d[x]=1;
	long long s=0;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y==f){
			continue;
		}
		dfs(y,x);
	}
	if(e[x].size()){
		memset(k,0,sizeof(k));
		int z=1;
		k[1]=1;
		for(int i=0;i<e[x].size();i++){
			int y=e[x][i];
			if(y==f){
				continue;
			}
			for(int j=z;j>0;j--){
				for(int l=0;l<a[y].size();l++){
					k[j+a[y][l]]+=k[j]*b[y][l];
				}
				k[j]=0;
			}
			z+=b[y][b[y].size()-1];
			
		}
		for(int j=1;j<=z;j++){
			
		}
		for(int i=1;i<n;i++){
			
		}
	}
	else{
		a[x].push_back(1);
		b[x].push_back(1);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
		for(int i=1;i<n;i++){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1);
	}
	return 0;
} 
