//贵阳市第一中学 王文彬 GZ-027 
#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(k<(n+1)*n/2-1||(s=="0"&&k!=0)){
			cout<<"Impossible"<<endl;
		}
		else if(s=="0"&&k==0) cout<<"0"<<endl;
		else{
			int k1=k-(n+1)*n/2+1;
			if(k1==0){
				cout<<"1"<<s<<endl;
			}
			else{
				while(k){
					int ii;
					for(int i=1;;i++){
						if(i>=s.size()){
							ii=s.size()-1;
						}
						else ii=i;
						if(k>=ii){
							k-=ii;
							cout<<"0";
						}
						else{
							if(k!=0){
								cout<<"1";
							}
							break;
						}
					}
				}
				cout<<endl;	
			}
		}
	}
	return 0;
}
