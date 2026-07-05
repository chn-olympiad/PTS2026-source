#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m;
bool f=0;
int a[N],b[N],op[N],ans[N];
int dq[1005],ql,qr;
void dfs(int u){
	if(u==(n-m+1)){
		ql=500;
		qr=499;
		for(int i=1;i<=n;i++){
			dq[++qr]=a[i];
		}
		for(int i=1;i<=n-m;i++){
			if(op[i]==1){
				int op1=dq[ql++];
				int op2=dq[ql++];
				dq[++qr]=op1^op2;
			}else{
				int op1=dq[qr--];
				int op2=dq[qr--];
				dq[--ql]=op1^op2;
			}
		}
		int cnt=0;
		for(int i=ql;i<=qr;i++){
			if(dq[i]!=b[++cnt]) return;
		}
		f=1;
		return;
	}
	op[u]=1;
	dfs(u+1);
	if(f) return;
	op[u]=2;
	dfs(u+1);
	if(f) return;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		f=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c<=2){
			dfs(1);
			if(f){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<op[i]<<" ";
				}
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
		}else if(c==3){
			int ans=0;
			for(int i=1;i<=n;i++){
				ans^=a[i];
			}
			if(ans==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++){
					cout<<1<<" ";
				}
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
		}
	}
	return 0;
}
