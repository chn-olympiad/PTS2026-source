#include <bits/stdc++.h>
//#define int long long
using namespace std;
const int MAXN=500;
const long long INF=0x3f3f3f3f,INFLL=0x3f3f3f3f3f3f3f3fll;
int C,T,n,m,a[MAXN],b[MAXN],tmp[MAXN*2];
vector<int> ans;
int l,r;
bool dfs(int i){
//	for(int j=l;j<=r;j++) cout<<tmp[j]<<" ";cout<<endl;
	if(i==m){
		for(int j=1;j<=m;j++){
			if(tmp[l-1+j]!=b[j]) return false;
		}
		return true;
	}
	int a=tmp[l],b=tmp[l+1];
	ans.push_back(1);
	tmp[++r]=a^b,l+=2;
	if(dfs(i-1)) return true;
	r--,l-=2;
	tmp[l]=a,tmp[l+1]=b;
	ans.pop_back();
	
	ans.push_back(2);
	a=tmp[r],b=tmp[r-1];
	tmp[--l]=a^b,r-=2;
	if(dfs(i-1)) return true;
	l++,r+=2;
	tmp[r]=a,tmp[r-1]=b;
	ans.pop_back();
	
	return false;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		ans.clear();
		for(int i=1;i<=n;i++) cin>>a[i],tmp[i+500]=a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++){
				sum^=a[i];
			}
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
			continue;
		}
		l=501,r=500+n;
		if(dfs(n)){
			cout<<"Yes\n";
			for(int x:ans) cout<<x<<" ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
