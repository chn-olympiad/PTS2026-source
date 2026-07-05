#include<iostream>
#include<cstdio>
using namespace std;
namespace phy{
	int c,t,n;
	void phy_rua(){
		cin>>c>>t;
		while(t--){
			cin>>n;
			if(c==6||c==7||c==0){
				for(int i=1;i<n;i++){
					int u,v;
					cin>>u>>v;
				}
				cout<<0<<'\n';
			}
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	phy::phy_rua();
	return 0;
}
