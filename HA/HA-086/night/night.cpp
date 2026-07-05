#include<bits/stdc++.h>
using namespace std;
const int N=100;
int a[N],b[N],n,m;
vector<int>ans;
bool dfs(int l,int r){
	if(r-l+1<=m){
		bool flag=0;
		for(int i=l,k=1;i<=r;i++,k++){
			if(a[i]!=b[k]) flag=1;
		}
		return !flag;
	}
	int tmp=a[l],tmp1=a[l+1];
	l+=2,a[++r]=tmp^tmp1;
	if(dfs(l,r)){
		ans.push_back(1);
		return true;
	}
	l-=2,r--;
	a[l]=tmp,a[l+1]=tmp1;
	tmp=a[r-1],tmp1=a[r];
	r-=2,a[--l]=tmp^tmp1;
	if(dfs(l,r)){
		ans.push_back(2);
		return true;
	}
	r+=2,l++;
	a[r]=tmp1,a[r-1]=tmp;
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	int C,T;
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i+30];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(C<=2){
			if(dfs(31,30+n)){
				reverse(ans.begin(),ans.end());
				cout<<"Yes\n";
				for(auto t:ans) cout<<t<<" ";
				cout<<"\n";
				ans.clear();
			}else{
				cout<<"No\n";
			}
		}else if(C==3){
			int res=0;
			for(int i=1;i<=n;i++) res^=a[i];
			if(res==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<"1 ";
			}
			else cout<<"No\n";
		}else cout<<"No\n";
	}
}
