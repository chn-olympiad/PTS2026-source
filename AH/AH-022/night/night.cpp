#include<bits/stdc++.h>
#define forr(i,a,b) for(int i=(a);i<=(b);i++)
#define roff(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
//#define int long long
const int N=255;
int c,T,n,m,a[N],b[N];
int stk[N],tmp[N];
int dfs(int dp,int l,int r){
	if(dp>n-m){
		forr(i,l,r){
			if(tmp[i]!=b[i-l+1]){
				return 0;
			}
		}
		return 1;
	}
	stk[dp]=1;
	int tt=tmp[r+1];
	tmp[r+1]=tmp[l]^tmp[l+1];
	if(dfs(dp+1,l+2,r+1))return 1;
	tmp[r+1]=tt;
	stk[dp]=2;
	tt=tmp[l-1];
	tmp[l-1]=tmp[r]^tmp[r-1];
	if(dfs(dp+1,l-1,r-2))return 1;
	tmp[l-1]=tt;
	return 0;
}
void work(){
	cin>>n>>m;
	forr(i,1,n)cin>>a[i];
	forr(j,1,m)cin>>b[j];
	if(m==1){
		int s=0;
		forr(i,1,n)s^=a[i];
		if(s==b[1]){
			cout<<"Yes\n";
			forr(i,1,n-1)cout<<1<<' ';
			cout<<endl;
		}else{
			cout<<"No\n";return ;
		}
	}
	if(n<=16){
		forr(i,n+1,n+n)tmp[i]=a[i-n];
		if(dfs(1,n+1,n+n)){
			cout<<"Yes\n";
			forr(i,1,n-m)cout<<stk[i]<<' ';
			cout<<endl;
		}else{
			cout<<"No\n";
		}
		forr(i,1,n+n+n)tmp[i]=stk[i]=a[i]=b[i]=0;
		
		return ;
	}
	cout<<"No\n";
}
signed main(){
	ios::sync_with_stdio(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)work();
	return 0;
}
