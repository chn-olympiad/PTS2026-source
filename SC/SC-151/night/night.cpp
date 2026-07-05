#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T;
int n,m;
int a[255];
int b[255];
int p[1055];
int ct[105];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		memset(ct,0,sizeof(ct));
		int sum=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			for(int j=0;j<=40;j++){
				if(a[i]&(1ll<<j)){
					ct[j]++;
				}
			}
			sum^=a[i];
		} 
		int sumt=0;
		for(int i=1;i<=m;i++){
			cin>>b[i];
			for(int j=0;j<=40;j++){
				if(b[i]&(1ll<<j)){
					ct[j]--;
				}
			}
			sumt^=b[i];
		}
		if(m>n){
			cout<<"No\n";
			continue;
		}
		if(sum!=sumt/*||fll*/){
			cout<<"No\n";
			continue;
		}
		if(m==1){
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<1<<' ';
				}
				cout<<endl;
			}
			else{
				cout<<"No\n";
			}
			continue;
		}
		else{
			if(n==m){
				int flg=0;
				for(int i=1;i<=n;i++){
					if(a[i]!=b[i]){
						flg=1;
						break;
					}
				}
				if(flg){
					cout<<"No\n";
				}
				else{
					cout<<"Yes\n\n";
				}
				continue;
			}
			if(n-m<=27){
				int t=(1<<(n-m));
				int cn=0;
				for(int i=0;i<t;i++){
					int l=n+1,r=n+n;
//					for(int j=1;j<=n*4;j++){
//						p[j]=0;
//					}
					for(int j=l;j<=r;j++){
						p[j]=a[j-n];
					}
//					cout<<"->"<<l<<' '<<r<<endl;
					for(int j=0;j<n-m;j++){
						if((1<<j)&i){
							p[r+1]=(p[l]^p[l+1]);
//							cout<<r+1<<"<-"<<l<<' '<<l+1<<endl;
							r++;
							l+=2;
						}
						else{
							p[l-1]=(p[r]^p[r-1]);
//							cout<<l-1<<"<-"<<r<<' '<<r-1<<endl;
							l--;
							r-=2;
						}
					}
//					cout<<"<-";
//					for(int j=1;j<=3*n;j++){
//						cout<<p[j]<<' ';
//					}
//					cout<<endl;
					int flg=0;
//					cout<<"//:";
//					for(int j=1;j<=m;j++){
//						cout<<'('<<l+j-1<<')'; 
//						cout<<p[l+j-1]<<' ';
//					}
					for(int j=1;j<=m;j++){
						if(b[j]!=p[l+j-1]){
							flg=1;
							break;
						}
					}
//					cout<<endl;
//					cout<<"->"<<l<<' '<<r<<endl;
					if(flg==0){
						cn=1;
						cout<<"Yes\n";
						for(int j=0;j<n-m;j++){
							if((1<<j)&i){
								cout<<1<<' ';
							}
							else{
								cout<<2<<' ';
							}
						}
						cout<<endl;
						break;
					}
				}
				if(cn==0){
					cout<<"No\n";
					continue;
				}
			}
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n;i++){
					cout<<1<<' ';
				}
				cout<<endl;
			}
		}
	}
}
/* 
i got aked by sx 
no ACs 
3 tries left.
**sigh**
749318
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/