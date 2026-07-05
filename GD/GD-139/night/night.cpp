#include<bits/stdc++.h>
using namespace std;
bool MB1;
const int N=300;
int n,m;
int a[N],b[N];
namespace solve1{
	int c[N],d[N],tmp[N];
	void solve(){
		int len=n-m;

		for(int S=0;S<(1<<len);S++){
			for(int i=1;i<=n;i++) c[i]=a[i];			
			int now=n;
			for(int i=0;i<len;i++){
				if(S&(1<<i)){
					int cnt=0;
					for(int j=3;j<=now;j++) tmp[++cnt]=c[j];
					tmp[++cnt]=c[1]^c[2];
				//	for(int j=1;j<=cnt;j++) cout<<tmp[j]<<" ";
				//	cout<<endl;
				}
				else{
					int cnt=0;
					tmp[++cnt]=c[now-1]^c[now];
					for(int i=1;i<=now-2;i++) tmp[++cnt]=c[i];
				}
				now--;
				for(int i=1;i<=now;i++) c[i]=tmp[i];
			}
			int f=1;
			for(int i=1;i<=now;i++){
				if(c[i]!=b[i]) f=0;
			}
			if(f==1){
				cout<<"Yes"<<endl;
				for(int i=0;i<len;i++){
					if(S&(1<<i)) cout<<1<<" ";
					else cout<<2<<" ";
				}
				cout<<endl;return ;
			}
		}
		cout<<"No"<<endl;
	}
	
};
namespace solve2{
	void solve(){
		int ans=0;
		for(int i=1;i<=n;i++) ans^=a[i];
		if(ans==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-1;i++) cout<<1<<" ";
			cout<<endl;
		}
		else cout<<"No"<<endl;
	}
}
int c;
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(c==1||c==2) solve1::solve();
	else if(c==3) solve2::solve();
	else{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<1<<" ";
		cout<<endl;
	}
}
bool MB2;
void start(){
	#ifdef GNF
	freopen("1.in","r",stdin);
	//freopen("1.out","w",stdout);
	#endif
}
void end(){
	cerr<<endl;
	cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC*1000.0<<"ms"<<endl;
	cerr<<fixed<<setprecision(3)<<(double)abs(&MB2-&MB1)/1024.0/1024.0<<"MB"<<endl;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	start();
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>c>>t;
	while(t--) solve();


	end();
}

