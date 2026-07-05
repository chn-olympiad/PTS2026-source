#include<bits/stdc++.h>
using namespace std;
namespace Sol1{
	int n,K,a[20],b[20];
	void solve(){
		int T;
		cin>>T;
		while(T--){
			string s;
			int F=0;
			cin>>n>>K>>s;
			for(int i=1;i<=n;i++) a[i]=s[i-1]-'0';
			for(int m=n;m<=15;m++){
				for(int S=0;S<(1<<m);S++){
					for(int i=1;i<=m;i++) b[i]=(S>>(i-1))&1;
					
					int f=1;
					for(int i=1;i+n-1<=m;i++){
						int f2=0;
						for(int j=i;j<=i+n-1;j++){
							if(a[j-i+1]!=b[j]){
								f2=1;
							}
						}
						if(!f2){
							f=0;
							break;
						}
					}
					if(f) continue;
					
					int cnt=0;
					for(int l=1;l<=m;l++){
						for(int r=l;r<=m;r++){
							if(r-l+1<=n && a[r-l+1]<b[r]) break;
							if(r-l+1<=n && a[r-l+1]>b[r]){
								cnt+=m-r+1;
								break;
							}
							if(r-l+1>=n) break;
							cnt++;
						}
					}
					if(cnt==K){
						for(int i=1;i<=m;i++) cout<<b[i];
						cout<<'\n';
						F=1;
						break;
					}
				}
				if(F) break;
			}
			if(!F) cout<<"Impossible\n";
		}
	}
}
namespace Sol2{
	int n,K,f[2010],pre[2010];
	void solve(){
		int T;
		cin>>T;
		while(T--){
			cin>>n>>K;
			for(int i=1;i<=n;i++){
				char c;
				cin>>c;
			}
			K-=(n+2)*(n-1)/2;
			if(K<0){
				cout<<"Impossible\n";
				continue;
			}
			f[0]=0;
			for(int i=1;i<=K;i++){
				f[i]=1e9;
				int sum=0;
				for(int j=1;j<=i && sum<=i;j++){
					sum+=min(j,n-1);
					if(sum<=i && f[i-sum]+j+1<f[i]){
						f[i]=f[i-sum]+j+1;
						pre[i]=j;
					}
				}
			}
			for(int i=1;i<=n;i++) cout<<0;
			int ans=1e9,id=0;
			for(int i=0;i*(n-1)<=K;i++){
				if(f[K-i*(n-1)]+i+n<ans){
					ans=f[K-i*(n-1)]+i+n;
					id=i;
				}
			}
			for(int i=1;i<=id;i++) cout<<0;
			int p=K-id*(n-1);
			K-=id*(n-1);
			while(p){
				cout<<1;
				for(int i=1;i<=pre[p];i++){
					K-=min(i,n-1);
					cout<<0;
				}
				p=K;
			}
			cout<<'\n';
		}
	}
	
	
	void calc(int n,int K){
		K-=(n+2)*(n-1)/2;
		if(K<0){
			cout<<"Impossible\n";
			return;
		}
		f[0]=0;
		for(int i=1;i<=K;i++){
			f[i]=1e9;
			int sum=0;
			for(int j=1;j<=i && sum<=i;j++){
				sum+=min(j,n-1);
				if(sum<=i && f[i-sum]+j+1<f[i]){
					f[i]=f[i-sum]+j+1;
					pre[i]=j;
				}
			}
		}
		for(int i=1;i<=n;i++) cout<<0;
		int ans=1e9,id=0;
		for(int i=0;i*(n-1)<=K;i++){
			if(f[K-i*(n-1)]+i+n<ans){
				ans=f[K-i*(n-1)]+i+n;
				id=i;
			}
		}
		for(int i=1;i<=id;i++) cout<<0;
		int p=K-id*(n-1);
		K-=id*(n-1);
		while(p){
			cout<<1;
			for(int i=1;i<=pre[p];i++){
				K-=min(i,n-1);
				cout<<0;
			}
			p=K;
		}
		cout<<'\n';
	}
}

namespace Sol3{
	int n,K,f[2010],pre[2010];
	void solve(){
		int T;
		cin>>T;
		while(T--){
			cin>>n>>K;
			for(int i=1;i<=n;i++){
				char c;
				cin>>c;
			}
			K-=(n+2)*(n-1)/2;
			if(K<0){
				cout<<"Impossible\n";
				continue;
			}
			int F=0,id1=0,id2=0,id3=0,ans=1e9;
			for(int i=0;i<=K;i++){
				for(int j=0;j<=K;j++){
					for(int k=0;k<=K;k++){
						int w=(n+j+1+n+i+j+2*k)*i/2+(n+n+j-1)*j/2+k*(n-1);
						if(w>K) break;
						if(w==K && i+j+k+n<ans){
							ans=i+j+k+n;
							id1=i;
							id2=j;
							id3=k;
							F=1;
						}
					}
				}
			}
			if(F){
				for(int kk=1;kk<=id1;kk++) cout<<0;
				for(int kk=1;kk<=n+id2;kk++) cout<<1;
				for(int kk=1;kk<=id3;kk++) cout<<0;
				cout<<'\n';
			}
			if(!F) cout<<"Impossible\n";
		}
	}
}

namespace Sol4{
	int n,K,f[2010][2010],pre[2010][2010],Pre[2010][2010];
	void solve(){
		int T;
		cin>>T;
		while(T--){
			int p=0;
			cin>>n>>K;
			for(int i=1;i<=n;i++){
				char c;
				cin>>c;
				if(c=='0') p=i;
			}
			if(p==n){
				Sol2::calc(n,K);
				continue;
			}
			K-=(p+1)*p/2+n-p-1;
			if(K<0){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=50;i++) for(int j=1;j<=K;j++) f[i][j]=0;
			f[0][0]=1;
			for(int len=1;len<=50;len++){
				for(int i=1;i<=K;i++){
					for(int j=1;j*(j+1)/2<=i && j+1<=len;j++){
						int w=(j+1)*j/2;
						if(j>=p) w+=(j-p)*(len-j-1)+((p==n-1 || j==len-1)?0:len-j-1);
						if(w<=i && f[len-j-1][i-w]){
							f[len][i]=1;
							pre[len][i]=j;
							Pre[len][i]=w;
						}
					}
				}	
			}
			
			int F=0,id1=0,id2=0,id3=0,id4=0,id5=0,ans=1e9;
			for(int i=0;i<=K && i*i<=K*3;i++){
				for(int j=0;j<=K;j++){
					for(int k=0;k<=K && k*k<=K*3;k++){
						for(int kk=0;kk<=K && i+j+k+kk+n<ans;kk++){
							int w=((n-p+k+j+kk)+(p+1)+(n-p+k+j+kk)+(i+p))*i/2+(j+1)*j/2;
							if(j>=p) w+=(j-p)*kk+(p==n-1?0:kk);
							if(w>K) break;
							if(f[kk][K-w] && i+j+k+kk+n<ans){
								ans=i+j+k+kk+n;
								id1=i;
								id2=j;
								id3=k;
								id4=kk;
								id5=K-w;
								F=1;
							}	
						}
						
					}
				}
			}
			if(F){
				for(int i=1;i<=id1;i++) cout<<0;
				for(int i=1;i<=p;i++) cout<<0;
				for(int i=1;i<=n-p;i++) cout<<1;
				for(int i=1;i<=id3;i++) cout<<1;
				for(int i=1;i<=id2;i++) cout<<0;
				int x=id4,y=id5;
				while(x && y){
					int z=pre[x][y],w=Pre[x][y];
					cout<<1;
					for(int i=1;i<=z;i++) cout<<0;
					x-=z+1;
					y-=w;
				}
				cout<<'\n';
			}else cout<<"Impossible\n";
		}
	}
}


int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int C;
	cin>>C;
	if(C<=3){
		Sol1::solve();
		return 0;
	}
	if(C<=6){
		Sol2::solve();
		return 0; 
	}
	if(C<=9){
		Sol3::solve();
		return 0;
	}
	if(C<=12){
		Sol4::solve();
		return 0;
	}
	return 0;
}
