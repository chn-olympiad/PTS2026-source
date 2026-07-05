#include<bits/stdc++.h> 
using namespace std;
const int N=(1<<8);
int n,m,a[N],b[N],T,xort,c[N<<2],flag=0,csd;
vector<int> cz;
bool check(int t,int h) {
	for(int i=t,j=1;i<=h;i++,j++)
		if(c[i]!=b[j]) {return 0;}
	return 1;
}
void dfs(int l,int r){
	if(flag) return ;
	if(r-l+1==m) {
		if(check(l,r)) {
			cout<<"Yes\n";
			for(auto i:cz)
				cout<<i<<' ';
			cout<<'\n';
			flag=1;
		}
		return;
	}
	int xort1=c[l-1];
	c[l-1]=c[r]^c[r-1];
	cz.push_back(2);
	dfs(l-1,r-2);
	cz.pop_back();
	c[l-1]=xort1;
	
	cz.push_back(1);
	xort1=c[r+1];
	c[r+1]=c[l]^c[l+1];
	dfs(l+2,r+1);
	c[r+1]=xort1;
	cz.pop_back();

}
bool check1() {
	int xort1=0,wz=4;
	b[m+1]=-1e9;
	for(int i=4;i<=n;i++){
		xort1^=a[i];
		if(xort1==b[wz]) ++wz;
	}
//	cout<<wz<<' '<<m<<' '<<xort1<<' '<<b[wz]<<'\n';
	return (wz==m); 
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0),cout.tie(0);
//	cin.sync_with_stdio(0);
//	cout.sync_with_stdio(0);
	cin>>csd>>T;
	while(T--) {
		flag=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i],xort^=a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1) {
			if(xort==b[1]) {
				cout<<"Yes\n";
				for(int i=1;i<n;i++)
					cout<<1<<" \n"[i==n-1];
			}else cout<<"No\n"; 
		}else if(n-m<=20) {
			for(int i=n-m+1;i<=(n<<1)-m;i++)
				c[i]=a[i-n+m];
			dfs(n-m+1,2*n-m);
			if(!flag)cout<<"No\n";
		}else if(7<=csd&&csd<=11) {
			//性质A
			if(!check1()) cout<<"No\n";
			else cout<<"Yes\n";
		}
	}
	return 0;
}
/*
当m=1，原式只要异或和为b[1]即可
当性质D,2m>=n就是可以枚举中间一段只要其余异或和为0即可
不对
3 1 3 4 5
3 4 5 2 
就有问题，假了

A就是第2,3个1不可以移动
*/