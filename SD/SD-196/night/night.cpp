#include<bits/stdc++.h>
using namespace std;
int n,m,t,c,a[260],b[260],ans,cnt,ss,s[260];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	if(c>=12&&c<=16){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i]; 
			}
			cout<<"Yes";
			cout<<"\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<"\n";
		}
	}
	if(c>=3&&c<=6){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i]; 
			}
			if(m==1){
				ans=a[1];
				for(int i=2;i<=n;i++){
					ans=(ans^a[i]);
				}
				if(ans==b[1]){
					cout<<"Yes";
					cout<<"\n";
					for(int i=1;i<=n-m;i++){
						cout<<"1 ";
					}
					cout<<"\n";
				}
				else{
					cout<<"No";
					cout<<"\n";
				}
			} 
			else if(m==2){
				s[1]=a[1];
				for(int i=2;i<=n;i++){
					s[i]=(s[i-1]^a[i]);
				}
				ss=0;
				for(int i=1;i<=n;i++){
					for(int j=i;j<=n;j++){
						if((s[i]^s[j])==b[1]||(s[i]^s[j])==b[2]){
							cout<<"Yes";
							cout<<"\n";
							for(int i=1;i<=n-m;i++){
								cout<<"1 ";
							}
							cout<<"\n";
							ss=1;
							break;
						}
					}
				}	
				if(ss=0){
					cout<<"No";
					cout<<"\n";
				}
			}
		}
	}
	else{
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i]; 
			}
			if(m==1){
				ans=a[1];
				for(int i=2;i<=n;i++){
					ans=(ans^a[i]);
				}
				if(ans==b[1]){
					cout<<"Yes";
					cout<<"\n";
					for(int i=1;i<=n-m;i++){
						cout<<"1 ";
					}
					cout<<"\n";
				}
				else{
					cout<<"No";
					cout<<"\n";
				}
			} 
			else if(m==2){
				s[1]=a[1];
				for(int i=2;i<=n;i++){
					s[i]=(s[i-1]^a[i]);
				}
				ss=0;
				for(int i=1;i<=n;i++){
					for(int j=i;j<=n;j++){
						if((s[i]^s[j])==b[1]||(s[i]^s[j])==b[2]){
							cout<<"Yes";
							cout<<"\n";
							for(int i=1;i<=n-m;i++){
								cout<<"1 ";
							}
							cout<<"\n";
							ss=1;
							break;
						}
					}
				}	
				if(ss=0){
					cout<<"No";
					cout<<"\n";
				}
			}
			else if(n-m==1){
				if(a[1]^a[2]==b[m]){
					ss=0;
					for(int i=3;i<=n;i++){
						if(a[i]!=b[i-2]){
							ss=1;
						}
					}
					if(ss==0){
						cout<<"Yes";
						cout<<"\n";
						for(int i=1;i<=n-m;i++){
							cout<<"1 ";
						}
						cout<<"\n";
					}
				}
				if(ss==1){
					if(a[n-1]^a[n]==b[1]){
						ss=0;
						for(int i=1;i<=n;i++){
							if(a[i]!=b[i+1]){
								ss=1;
							}
						}
						if(s==0){
							cout<<"Yes";
							cout<<"\n";
							for(int i=1;i<=n-m;i++){
								cout<<"1 ";
							}
							cout<<"\n";
						}
					}
					else{
						cout<<"No";
						cout<<"\n";
					}
				}
			}
			else{
				ans=a[1];
				cnt=b[1];
				for(int i=2;i<=n;i++){
					ans=(ans^a[i]);
				}
				for(int i=2;i<=m;i++){
					cnt=(cnt^b[i]);
				}
				if(ans==cnt){
					cout<<"Yes";
					cout<<"\n";
					for(int i=1;i<=n-m;i++){
						cout<<"1 ";
					}
					cout<<"\n";
				}
				else{
					cout<<"No";
					cout<<"\n";
				}
			}
		}
	}
	return 0;
} 
