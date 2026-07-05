#include<bits/stdc++.h>
using namespace std;
namespace Sol1{
	int n,m,a[20],b[20];
	void solve(){
		int T;
		cin>>T;
		while(T--){
			int F=0;
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			for(int i=1;i<=m;i++) cin>>b[i];
			for(int S=0;S<(1<<(n-m));S++){
				deque<int> q;
				for(int i=1;i<=n;i++) q.push_back(a[i]);
				for(int i=1;i<=n-m;i++){
					if(S&(1<<(i-1))){
						int x=q.back(); q.pop_back();
						int y=q.back(); q.pop_back();
						q.push_front(x^y);
					}else{
						int x=q.front(); q.pop_front();
						int y=q.front(); q.pop_front();
						q.push_back(x^y);
					}
				}
				int f=1;
				for(int i=1;i<=m;i++){
					int x=q.front(); q.pop_front();
					if(x!=b[i]) f=0;
				}
				if(f){
					cout<<"Yes\n";
					for(int i=1;i<=n-m;i++) cout<<(1+((S>>(i-1))&1))<<' ';
					cout<<'\n';
					F=1;
					break;
				}
			}
			if(F) continue;
			cout<<"No\n";
		}
	}
}
namespace Sol2{
	int n,m;
	void solve(){
		int T,x;
		cin>>T;
		while(T--){
			int sum=0;
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>x;
				sum^=x;
			}
			cin>>x;
			if(sum==x){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<1<<' ';
				cout<<'\n';
			}else{
				cout<<"No\n";
			}
		}
	}
}
namespace Sol3{
	int n,m,a[310],b[310];
	
	void calc(int i,int j){
		int x=i,y=n-j+1,z=j-i-1,ff=0;
		while(x>=4){
			x-=3;
			cout<<"1 1 2 ";
		}
		while(y>=4){
			y-=3;
			cout<<"2 2 1 ";
		}
		if(x>y) ff=1,swap(x,y);
		if(x==0 && y==1){
			
		}else if(x==1 && y==2){
			if(ff) cout<<"1 2 ";
			else cout<<"2 1 ";
		}else if(x==1 && y==3){
			if(ff) cout<<"1 2 1 ";
			else cout<<"2 1 2 ",ff^=1;
		}else if(x==2 && y==3){
			if(ff) cout<<"2 1 1 2 ";
			else cout<<"1 2 2 1 ";
		}
		
		while(z>=4){
			if(ff) cout<<"2 2 1 ";
			else cout<<"1 1 2 ";
			z-=3;
		}
		if(z==2){
			if(ff) cout<<"2 ";
			else cout<<"1 ";
		}
		cout<<'\n';
	}
	
	void solve(){
		int T;
		cin>>T;
		while(T--){
			int F=0;
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			for(int i=1;i<=m;i++) cin>>b[i];
			for(int i=0;i<=n;i++){
				for(int j=i+1;j<=n+1;j++){
					int x=i,y=n-j+1,z=j-i-1;
					while(x>=4) x-=3;
					while(y>=4) y-=3;
					while(z>=4) z-=3;
					if(x==y) continue;
					if(z==3 || z==0) continue;
					if(x>y) swap(x,y),z=3-z;
					if((x==0 && y==1) || (x==1 && y==2) || (x==1 && y==3) || (x==2 && y==3)){
						int sum1=0,sum2=0;
						for(int k=1;k<=n;k++){
							if(k<=i || k>=j) sum1^=a[k];
							else sum2^=a[k];
						}
						if(z==1){
							if(sum2==b[1] && sum1==b[2]){
								F=1;
								cout<<"Yes\n";
								calc(i,j);
								break;
							}
						}else{
							if(sum2==b[2] && sum1==b[1]){
								F=1;
								calc(i,j);
								break;
							}
						}
					}
				}
				if(F) break;
			}
			if(!F){
				cout<<"No\n";
				continue;
			}
		}
	}
}

namespace Sol4{
	int n,m,a[310],b[310],f[260][260],pre[260][260];
	
	void solve(){
		int T;
		cin>>T;
		while(T--){
			memset(f,0,sizeof(f));
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			for(int i=1;i<=m;i++) cin>>b[i];
			while(n && m && a[1]==b[1]){
				if(n>1 && m==1) break;
				for(int i=1;i<n;i++) a[i]=a[i+1];
				for(int i=1;i<m;i++) b[i]=b[i+1];
				n--; m--;
			} 
			f[0][0]=1;
			for(int i=1;i<=n;i++){
				for(int j=1;j<=m;j++){
					int sum=0;
					for(int k=i;k>=1;k--){
						sum^=a[k];
						if(i>k && (i-k+1)%3==1 && f[k-1][j-1] && !f[i][j] && sum==b[j]){
							f[i][j]=1;
							pre[i][j]=k;
						}
					}
				}
			}
			if(!f[n][m]){
				cout<<"No\n";
				continue;
			}
			cout<<"Yes\n";
			int x=n,y=m;
			while(y){
				int k=pre[x][y];
				while(x>k+3){
					cout<<"2 2 1 ";
					x-=3;
				}
				cout<<"2 2 ";
				y--; x=k-1;
			}
			for(int i=1;i<=m;i++) cout<<"1 ";
			cout<<'\n';
		}
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int C;
	cin>>C;
	if(C<=2){
		Sol1::solve();
		return 0;
	}
	if(C==3){
		Sol2::solve();
		return 0; 
	}
	if(C<=6){
		Sol3::solve();
		return 0; 
	}
	if(C<=11){
		Sol4::solve();
		return 0;
	}
	return 0;
}
