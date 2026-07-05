#include<bits/stdc++.h>//n==1 yao te pan
using namespace std;
#define ll long long
int c,t;
string s;
int n,k,ji;
int pn(int n){
	int ans=0;
	for(int i=1;i<n;++i){
		ans+=n-i+1;
	}
	return ans;
}
int main(){
	freopen("string.in","r",stdin);
//	freopen("114514.out","w",stdout);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c==1 or c==2 or c==3){
		while(t--){
			cin>>n>>k;
			cin>>s;
			ji=pn(n);
			if(k<ji){
				cout<<"Impossible"<<'\n';
			}
			else if(k==ji){
				cout<<s<<'\n';
			}
			else{
				
			}
		}
	}
	else if(c==4 or c==5 or c==6){
		while(t--){
			cin>>n>>k;
			cin>>s;
			ji=pn(n);
			if(n==1){
				cout<<"Impossible"<<'\n';
			}
			else if(k<ji){
				cout<<"Impossible"<<'\n';
			}
			else if(k==ji){
				cout<<s<<'\n';
			}
			else{
				int qw,we,er,x;
				qw=2*k;
				we=(2-n)*(n-1);
				er=2*(n-1);
				x=qw-we;
				x=x/er;
				for(int i=1;i<x;++i){
					cout<<0;
				}
				ji=(2*x-n+2)*(n-1)/2;
//				cout<<'\n'<<x<<" "<<114514;
				ji=k-ji;
				int fz=ji,lo=0,ld=-1;
				while(ji>0){
					lo++;
					int mi=sqrt(2*ji);
					for(int i=mi;i>=1;--i){
						if(i*i+i<=2*ji){
							mi=i;
							break;
						}
					}
					lo+=mi;
					ji-=(mi*mi+mi)/2;
				}
				ji=fz;
				fz+=n-1;
				while(fz>0){
					ld++;
					int mi=sqrt(2*fz);
					for(int i=mi;i>=1;--i){
						if(i*i+i<=2*fz){
							mi=i;
							break;
						}
					}
					ld+=mi;
					fz-=(mi*mi+mi)/2;
				}
				fz=ji+n-1;
				if(ld<lo){
					ji=fz;
				}
				else{
					cout<<0;
				}
				while(ji>0){
					cout<<1;
					int mi=sqrt(2*ji);
					for(int i=mi;i>=1;--i){
						if(i*i+i<=2*ji){
							mi=i;
							break;
						}
					}
					for(int i=1;i<=mi;++i){
						cout<<0;
					}
					ji-=(mi*mi+mi)/2;
				}
				cout<<'\n';
			}
		}
	}
	else if(c==7 or c==8 or c==9){
		while(t--){
			cin>>n>>k;
			cin>>s;
			ji=pn(n);
			if(k<ji){
				cout<<"Impossible"<<'\n';
			}
			else if(k==ji){
				cout<<s<<'\n';
			}
			else{
				
			}
		}
	}
//	else if(true){
//		while(t--){
//			cin>>n>>k;
//			cin>>s;
//			
//		}
//	}
	else{
		while(t--){
			cin>>n>>k;
			cin>>s;
			ji=pn(n);
			if(k<ji){
				cout<<"Impossible"<<'\n';
			}
			else if(k==ji){
				cout<<s<<'\n';
			}
			else{
				
			}
		}
	}
	return 0;
}

