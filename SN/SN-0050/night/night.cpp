#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N=5e3+3;
const int mod=998244353;
int C,T,n,m,a[N],b[N];
int q[N+40],l,r,ans[N];
bool op;
int cz[N];
void dfs(int id){
	if(id>n-m){
		bool ll=true;
		l=41,r=n+40;
		for(int i=1;i<=n;i++)q[i+40]=a[i];
		for(int i=1;i<id;i++){
			if(cz[i]==1){
				q[++r]=(q[l]^q[l+1]);
				l+=2;
			}
			else{
				q[--l]=(q[r]^q[r-1]);
				r-=2;
			}
		}
		for(int i=l;i<=r;i++){
			if(q[i]!=b[i-l+1])ll=false;
		}
		if(ll){
			op=true;
			for(int i=1;i<=n-m;i++)ans[i]=cz[i];
		}
		return ;
	}
	cz[id]=1;
	dfs(id+1);
	if(op)return ;
	
	cz[id]=2;
	dfs(id+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=0;i<=500;i++)q[i]=-1145141919810;
		for(int i=1;i<=n;i++)cin>>a[i],q[i+40]=a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(C<=2){
			l=41,r=n+40;op=false;
			dfs(1);
			if(op){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)cout<<cz[i]<<" ";
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		else if(C==3){
			int ddd=0;
			for(int i=1;i<=n;i++)ddd^=a[i];
			if(ddd==b[1])cout<<"Yes"<<endl;
			else {
				cout<<"No"<<endl;
				continue;
			}
			for(int i=1;i<=n-m;i++)cout<<1<<" ";
			cout<<endl;
		}
	}	
	return 0;
}
