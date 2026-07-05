#include<iostream>
#include<vector>
using namespace std;
const int N=1e5+5;
int c,n,m,s,tt,x,y,r,rt,d[N],fa[N],dep[N];
vector<int> X,Y,t[N];
void dfs(int x,int fat){
	fa[x]=fat;dep[x]=dep[fat]+1;
	for(int i=0;i<t[x].size();i++){
		int y=t[x][i];
		if(y!=fat)dfs(y,x);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;d[x]++;d[y]++;
		t[x].push_back(y);
		t[y].push_back(x);
	}
	for(int i=1;i<=n;i++)if(d[i]>1)rt=i;
	dfs(1,0);
	cin>>m;
	while(m--){
		cin>>s>>tt>>x>>y>>r;
		X.clear();Y.clear();
		if(x){
			int S=s,T=tt;
			while(S!=T){
				if(dep[S]>dep[T]){
					X.push_back(S);
					S=fa[S];
				}else{
					X.push_back(T);
					T=fa[T];
				}
			}
			X.push_back(S);
		}else X.push_back(s);
		if(y){
			int S=s,T=tt;
			while(S!=T){
				if(dep[S]>dep[T]){
					Y.push_back(S);
					S=fa[S];
				}else{
					Y.push_back(T);
					T=fa[T];
				}
			}
			Y.push_back(S);
		}else Y.push_back(tt);
		int ans=0;
		for(int i=0;i<X.size();i++)
			for(int j=0;j<Y.size();j++){
				int root=X[i],p=Y[j];
				if(root==rt){
					if(p==rt)ans+=(1<=r);
					else ans+=(2<=r);
				}else{
					if(p==rt)ans+=(2<=r);
					else ans+=(3<=r);
				}
			}
		cout<<ans<<"\n";
	}
	return 0;
}
