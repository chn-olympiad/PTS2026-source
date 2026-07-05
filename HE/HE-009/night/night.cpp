#include<iostream>
using namespace std;
int cc,t;
namespace sim{
int a[40],b[40];
int c[40],op[40];
int n,m;
bool ok;
void dfs(int k,int st){
	if(ok) return ;
	if(k==m){
		for(int i=st;i<=st+k-1;++i){
			if(c[i]!=b[i-st+1]) return ;
		}
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;++i){
			cout<<op[i]<<' ';
		}
		cout<<endl;
		ok=1;
		return ;
	}
	int l1=c[st],l2=c[st+1],r1=c[st+k-1],r2=c[st+k-2];
	c[st+k]=l1^l2;
	op[n-k+1]=1;
	dfs(k-1,st+2);
	c[st]=l1;
	c[st+1]=l2;
	c[st+k-1]=r1;
	c[st+k-2]=r2;
	if(ok) return ;
	c[st-1]=r1^r2;
	op[n-k+1]=2;
	dfs(k-1,st-1);
	c[st]=l1;
	c[st+1]=l2;
	c[st+k-1]=r1;
	c[st+k-2]=r2;
	
}	
void did(){
	while(t--){
		cin>>n>>m;
		for(int i=20;i<n+20;++i){
			cin>>c[i];
		}
		for(int i=1;i<=m;++i){
			cin>>b[i];
		}
		ok=0;
		dfs(n,20);
		if(!ok) cout<<"No"<<endl;
	}	
}
}

namespace m3{
	int a[260],ans=0,pans=0;
	int n,m;
	void did(){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;++i){
				cin>>a[i];
				pans=pans^a[i];
			}
			if(m==1){
				cin>>ans;
				if(ans==pans){
					cout<<"Yes"<<endl;
					for(int i=1;i<=n-m;++i) cout<<1<<' ';
					cout<<endl;
				}
				else{
					cout<<"No"<<endl;
				}
			}
			else{
				int t1,t2;
				cin>>t1>>t2;
				int s1=0;int s2=0;
				for(int i=1;i<n;++i){
					s1=s1^a[i];
					s2=0;
					for(int j=n;j>i;--j){
						s2=s2^a[i];
						if(((s1^s2)==t1 && (pans^s1^s2)==t2) || ((s1^s2)==t2 && (pans^s1^s2)==t1)){
							cout<<"Yes"<<endl;
							for(int i=1;i<=n-m;++i) cout<<1<<' ';
							cout<<endl;
							goto end;
						}
					}
				}
				cout<<"No"<<endl;
				end:;
			}
		}	
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	cin>>cc>>t;
	cc=4;
	if(cc==1 || cc==2){
		sim::did();
	}
	if(3<=cc || cc<=6){
		m3::did();
	}
	
	return 0;
} 
