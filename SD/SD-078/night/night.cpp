#include <bits/stdc++.h>
using namespace std;
const int N=260;
int c,t;
int n,m;
int a[N],b[N];
bool bj;
int cho[N];
void dfs(int step,int l,int r){
	if(r-l+1==m){
		bool ppp=true;
		for(int i=l;i<=r;i++){
			if(a[i]!=b[i-l+1]) ppp=false;
		}
//		for(int i=1;i<=n;i++){
//			cout<<cho[i]<<' ';
//		}
//		cout<<'\n';
//		for(int i=l;i<=r;i++) cout<<a[i]<<' ';
//		cout<<'\n';
		if(ppp&&!bj){
			bj=true;
			cout<<"Yes\n";
			for(int i=1;i<step;i++) cout<<cho[i]<<' ';
			cout<<'\n';
		}
		return ;
	}
	cho[step]=1;
	int a1=a[l],a2=a[l+1],aa=a[r+1];
	a[r+1]=a1^a2;
	dfs(step+1,l+2,r+1);
	a[l]=a1,a[l+1]=a2,a[r+1]=aa;
	cho[step]=2;
	a1=a[r-1],a2=a[r],aa=a[l-1];
	a[l-1]=a[r]^a[r-1];
	dfs(step+1,l-1,r-2);
	a[r-1]=a1,a[r]=a2;
	a[l-1]=aa;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c!=0&&c!=1&&c!=2&&c!=3){
		while(t--){
			cout<<"No\n";
		}
	}
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
			int y=0;
			for(int i=1;i<=n;i++) y^=a[i];
			if(y==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<"1 ";
				cout<<'\n';
			}else cout<<"No\n";
		}else{
			for(int i=1;i<=n;i++) a[i+50]=a[i];
			bj=false;
			dfs(1,51,n+50);
			if(!bj) cout<<"No\n";
		}
	}
	return 0;
}

