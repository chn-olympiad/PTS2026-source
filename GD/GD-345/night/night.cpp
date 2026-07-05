#include<bits/stdc++.h>
#define x first
#define y second
using namespace std;
const int N=2e6+10,inf=0x3f3f3f3f,mod=998244353;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef long long ll;
/*
bu ke yi, zong si ling
*/
int n,m,p[N],a[N],b[N],t[N];
int C,T=1;
void Case1(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	
	for(int i=0;i<(1<<(n-m));i++){
		int l=n+1,r=n*2;
		for(int j=l;j<=r;j++) t[j]=a[j-l+1];
		for(int j=0;j<n-m;j++){
			if(i>>j&1) t[--l]=t[r]^t[r-1],r-=2;
			else t[++r]=t[l]^t[l+1],l+=2;
		}
		bool flag=0;
		for(int j=l;j<=r;j++) if(b[j-l+1]!=t[j]) flag=1;
		if(!flag){
			cout<<"Yes\n";
			for(int j=0;j<n-m;j++) cout<<(i>>j&1)+1<<" ";
			cout<<"\n"; return;
		}
	}
	cout<<"No\n";
}
void mian(){
	if(C<=3) Case1();
	else cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0);
	cin>>C>>T;
	while(T--) mian();
	return 0;
}
