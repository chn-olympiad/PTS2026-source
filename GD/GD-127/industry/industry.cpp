#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
const int N=1e5+10,B=17;
int n,c,m,rt;
vector<int> road[N],tpr1,tpr2,pth;
namespace Tsk1{
int rnk(int x,int y){
	if(n==2){
		return x==y?1:2;
	}
	if(x==rt){
		return y==rt?1:2;
	}
	if(x==y)return 1;
	if(y==rt)return 2;
	return 3;
}
void run(){
	for(int i=1;i<=n;i++){
		if(road[i].size()==n-1){
			rt=i;
			break;
		}
	}
	for(int i=1,s,t,ox,oy,r,res;i<=m;i++){
		// cerr<<i<<'\n';
		cin>>s>>t>>ox>>oy>>r;
		tpr1.clear(),tpr2.clear();
		pth.clear();
		pth.emplace_back(s);
		if(s!=t)pth.emplace_back(t);
		if(s!=rt and t!=rt)pth.emplace_back(rt);
		if(ox)tpr1=pth;
		else tpr1.emplace_back(s);
		if(oy)tpr2=pth;
		else tpr2.emplace_back(t);
		res=0;
		for(auto& t1:tpr1){
			for(auto& t2:tpr2){
				res+=(rnk(t1,t2)<=r);
			}
		}
		cout<<res<<'\n';
	}
}
}
namespace Tsk2{
	int f[N][B],dep[N];
	void dfs(int x){
		for(int i=1;(1<<i)<=dep[x];i++){
			f[x][i]=f[f[x][i-1]][i-1];
		}
		for(auto& i:road[x]){
			if(i==f[x][0])continue;
			f[i][0]=x;
			dep[i]=dep[x]+1;
			dfs(i);
		}
	}
	void proc(int& x,int rv){
		for(int i=0;rv;i++){
			if(rv&1)x=f[x][i];
			rv>>=1;
		}
	}
	int lca(int x,int y){
		if(dep[x]>dep[y])swap(x,y);
		proc(y,dep[y]-dep[x]);
		if(x==y)return x;
		for(int i=B-1;~i;i--){
			if(f[x][i]==f[y][i])continue;
			x=f[x][i],y=f[y][i];
		}
		return f[x][0];
	}
	void run(){
		dfs(1);
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox and oy){
				cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
				continue;
			}
			if(!ox and !oy){
				cout<<(s==t)<<'\n';
				continue;
			}
			cout<<1<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin>>c>>n;
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		road[x].emplace_back(y);
		road[y].emplace_back(x);
	}
	cin>>m;
	if(c==1){
		Tsk1::run();
		return 0;
	}
	Tsk2::run();
}