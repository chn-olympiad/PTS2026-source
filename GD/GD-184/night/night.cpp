#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N];
vector<int> A,B,ans;
bool dfs(vector<int> v){
//	for(auto i:v) printf("%d ",i);
//	printf("\n");
	if(v.size()==B.size()) return v==B;
	else{
		vector<int> nv;
		nv.push_back(v[(int)v.size()-1]^v[(int)v.size()-2]);
		for(int i=0;i<(int)v.size()-2;i++) nv.push_back(v[i]);
		if(dfs(nv)){
			ans.push_back(2);
			return true;
		}
		nv.clear();
		for(int i=2;i<(int)v.size();i++) nv.push_back(v[i]);
		nv.push_back(v[0]^v[1]);
		if(dfs(nv)){
			ans.push_back(1);
			return true;
		}
		return false;
	}
}
void solve(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
	}
	for(int i=1;i<=m;i++){
		scanf("%d",&b[i]);
	}
	if(m==1){
		int x=0;
		for(int i=1;i<=n;i++) x^=a[i];
//		cout<<x<<endl;
		if(x==b[1]){
			printf("Yes\n");
			for(int i=1;i<=n-1;i++) printf("1 ");
			printf("\n");
		}else{
			printf("No\n");
		}
		return ;
	}
	A.clear(),B.clear();
	for(int i=1;i<=n;i++) A.push_back(a[i]);
	for(int i=1;i<=m;i++) B.push_back(b[i]);
	ans.clear();
	if(dfs(A)){
		reverse(ans.begin(),ans.end());
		printf("Yes\n");
		for(auto i:ans) printf("%d ",i);
		printf("\n");
	}else{
		printf("No\n");
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) solve();
	return 0;
}
