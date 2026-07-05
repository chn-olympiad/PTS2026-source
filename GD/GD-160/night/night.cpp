#include<bits/stdc++.h>
using namespace std;
int C,T,n,m;
const int N=258;
int a[N],b[N];
void solve3(){
	int sum=0;
	cin>>n>>m;
	for(int x,i=1;i<=n;i++){
		cin>>x;
		sum^=x;
	}
	int y;cin>>y;
	if(sum==y){
		cout<<"Yes\n";
		for(int i=1;i<=n-1;i++)
			cout<<1<<" ";
		cout<<'\n';
	}
	else{
		cout<<"No\n";
	}
}
string res;
bool dfs(int depth,int l,int r){
	if(n-m==depth){
		for(int i=l,j=1;i<=r;i++,j++)
			if(a[i]!=b[j])
				return 0;
		return 1;
	}
	a[r+1]=a[l]^a[l+1];
	if(dfs(depth+1,l+2,r+1)){
		res+='1';
		return 1;
	}
	a[r+1]=0;
	a[l-1]=a[r-1]^a[r];
	if(dfs(depth+1,l-1,r-2)){
		res+='2';
		return 1;
	}
	a[l-1]=0;
	return 0;
}
void solve1(){
	cin>>n>>m;
	int sum=0,sumt=0;
	for(int i=1;i<=n;i++){
		cin>>a[i+n];
		sum^=a[i+n];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
		sumt^=b[i];
	}
	if(sum!=sumt)
		return cout<<"No\n",void();
	res="";
	if(dfs(0,n+1,n*2)){
		cout<<"Yes\n";
		reverse(res.begin(),res.end());
		for(int i=0;i<res.length();i++){
			cout<<res[i]<<" ";
		}
		cout<<'\n';
	}
	else{
		cout<<"No\n";
	}
}
void solve4(){
	cin>>n>>m;
	int sum=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		sum^=a[i];
	}
	for(int i=1;i<=m;i++)
		cin>>b[i];
//	vector<int> b1{},b2{};
//	for(int i=1;i<=n;i++){
//		if(a[i]==b[1])
//			b1.push_back(i);
//		if(a[i]==b[2])
//			b2.push_back(i);
//	}
	if(sum!=b[1]^b[2])
		return cout<<"No\n",void();
	
}

int main(){
	ios::sync_with_stdio(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	if(C==3){
		for(;T--;){
			solve3();
		}
		return 0;
	}
	if(C>=4&&C<=6){
		for(;T--;){
			solve4();
		}
		return 0;
	}
	for(;T--;){
		solve1();
	}
	return 0;
}
