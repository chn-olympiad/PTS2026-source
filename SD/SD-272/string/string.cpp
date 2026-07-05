#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,k;
string s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c>=4&&c<=6){
			int kk=n*(n+1)/2-1;
			if(kk>k||n==1) cout<<"Impossible"<<'\n';
			else{
				if((k-kk)%(n-1)==0){
					cout<<s;
					for(int i=1;i<=(k-kk)/(n-1);i++) cout<<0;
					cout<<'\n';
				}else{
					kk=(k-kk)%(n-1);
					vector<int> kt;
					for(int i=n-2;i>=1;i--){
						while(i*(i+1)/2<=kk){
							kt.push_back(i);
							kk-=i*(i+1)/2;
						}
					}
					if(kk) cout<<"Impossible"<<'\n';
					else{
						cout<<s;
						for(int i=1;i<=(k-kk)/(n-1);i++) cout<<0;
						for(int i=0;i<kt.size();i++){
							cout<<1;
							for(int j=1;j<=kt[i];j++) cout<<0;
						}
						cout<<'\n';
					}
				}
			}
		}else if(c>=7&&c<=9){
			int kk=n*(n+1)/2-1;
			if(kk>k||n==1) cout<<"Impossible"<<'\n';
			else{
				if((k-kk)%(n-1)==0){
					cout<<s;
					for(int i=1;i<=(k-kk)/(n-1);i++) cout<<1;
					cout<<'\n';
				}else{
					cout<<"Impossible"<<'\n';
				}
			}
		}else if(c>=1&&c<=3){
			if(s=="0") cout<<"Impossible"<<'\n';
			else cout<<0<<0<<s<<'\n';
		}else{
			cout<<"Impossible"<<'\n';
		}
	}
	return 0;
}
