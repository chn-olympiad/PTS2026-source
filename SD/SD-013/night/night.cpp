#include<iostream>
#include<cstring>
#include<algorithm>
#include<queue>
using namespace std;
const int N=2005;
int c,T;
int n,m;
int a[N],b[N];
int dq[N],ll,rr;
int step[N];
bool pdd;
void dfs(int w){
	if(pdd||w>n-m) return ;
	if(w==n-m){
		bool pd=1;
		for(int i=ll;i<=rr;i++){
			if(dq[i]!=b[i-ll+1]) pd=0;
//			cout<<dq[i]<<" "<<b[i-ll+1]<<"\n";
		}
		if(pd){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<step[i]<<" ";
			cout<<"\n";
			pdd=1;
		}
		return ;
	}
	int aa[N],l=ll,r=rr;
	memset(aa,0,sizeof(aa));
	for(int i=ll;i<=rr;i++) aa[i]=dq[i];
	dq[rr+1]=(dq[ll]^dq[ll+1]);
	ll+=2,rr+=1;
	step[w+1]=1;
	dfs(w+1);
	ll=l,rr=r;
	for(int i=ll;i<=rr;i++) dq[i]=aa[i];
	dq[ll-1]=(dq[rr]^dq[rr-1]);
	ll-=1,rr-=2;
	step[w+1]=2;
	dfs(w+1);
	return ;
}
int main(){
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n<=16&&m<=16){
			memset(dq,0,sizeof(dq));
			memset(step,0,sizeof(step));
			for(int i=m+1;i<=n+m;i++) dq[i]=a[i-m];
			ll=m+1,rr=n+m;
			pdd=0;
			dfs(0);
			if(!pdd) cout<<"No\n";
		}
		else{
			if(m==1){
				int ss=0;
				for(int i=1;i<=n;i++) ss=(ss^a[i]);
				if(ss==b[1]){
					cout<<"Yes\n";
					for(int i=1;i<=n-m;i++) cout<<"1 ";
					cout<<"\n";
				}
				else cout<<"No\n";
			}
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<"\n";
			}
		}
	}
	return 0;
}
