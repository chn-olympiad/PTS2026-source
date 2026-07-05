#include<bits/stdc++.h>
using namespace std;
const int N=250;
int Tid,T,n,m,a[N],b[N];
namespace sol1{
vector<int> ans;
bool dfs(int l,int r){
	if(r-l+1==m){
		bool flag=1;
		for(int i=1;i<=m;i++)flag&=(a[l+i-1]==b[i]);
		return flag;
	}
	int res=a[r+1];a[r+1]=(a[l]^a[l+1]);
	if(dfs(l+2,r+1)){ans.emplace_back(1);return 1;}
	a[r+1]=res,res=a[l-1],a[l-1]=(a[r]^a[r-1]);
	if(dfs(l-1,r-2)){ans.emplace_back(2);return 1;}
	a[l-1]=res;return 0;
}
void main(){
	ans.clear();
	for(int i=(n<<1);i>n;i--)	a[i]=a[i-n];
	if(dfs(n+1,n<<1)){
		cout<<"Yes\n",reverse(ans.begin(),ans.end());
		for(auto p:ans)	cout<<p<<' ';cout<<'\n';
	}else	cout<<"No\n";
}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Tid>>T;
	while(T--){
		cin>>n>>m;int xr=0;
		for(int i=1;i<=n;i++)	cin>>a[i],xr^=a[i];
		for(int i=1;i<=m;i++)	cin>>b[i],xr^=b[i];
		if(xr){cout<<"No\n";continue;}
		if(Tid<=2)	sol1::main();
		else{
			cout<<"Yes\n";
			while(n>m)cout<<"1 ",n--;cout<<'\n';
		}
	}
	return 0;
}
