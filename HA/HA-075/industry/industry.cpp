#include <iostream>
#include <vector>
using namespace std;
int root;
int func(int x,int y){
	if(y==root){
		if(x==root){
			return 1;
		}
		return 2;
	}
	if(x==root){
		return 2;
	}
	if(x==y){
		return 1;
	}
	return 3;
}
int cnt[1145141]={};
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int C;
	cin>>C;
	int n,m;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		cnt[u]++;
		cnt[v]++;
	}
	for(int i=1;i<=n;i++){
		if(cnt[i]>1){
			root=i;
			break;
		}
	}
	cin>>m;
	for(int i=0;i<m;i++){
		int s,t,o,p,r;
		vector<int> x,y;
		cin>>s>>t>>o>>p>>r;
		x.push_back(s);
		y.push_back(t);
		if(o){
			x.push_back(t);
			if(s!=root and t!=root){
				x.push_back(root);
			}
		}
		if(p){
			y.push_back(s);
			if(s!=root and t!=root){
				y.push_back(root);
			}
		}
		int ans=0;
		for(int j:x){
			for(int k:y){
				if(func(j,k)<=r){
					ans++;
				}
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}
