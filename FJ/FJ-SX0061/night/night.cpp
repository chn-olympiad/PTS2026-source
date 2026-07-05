#include<bits/stdc++.h>
using namespace std;
int c,TTT,n,m;
long long a[252],b[252];
vector<int>q;
vector<int>ans;
bool vis=false;
void test(){
	cin>>n>>m,ans.clear(),vis=false;
	long long sum1=0,sum2=0;
	for(int i=1;i<=n;++i)cin>>a[i],sum1^=a[i];
	for(int i=1;i<=m;++i)cin>>b[i],sum2^=b[i];
	if(sum1!=sum2){
		cout<<"No\n";
		return;
	}else{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;++i)cout<<"1 ";
		cout<<"\n";
		return;
	}
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>TTT;
	while(TTT--){
		test();
	}
	return 0;
}
