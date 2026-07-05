#include<bits/stdc++.h>
#include<vector>
using namespace std;
#define int unsigned long long
const int man=255;  
int c,T,n,k;
string s; 
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);	
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(c>=4&&c<=6){
			if((n*(n+1)/2-1)>k){
				cout<<"Impossible\n";
				continue;
			}
			if((k-(n*(n+1)/2-1))/(n-1)*(n-1)==(k-(n*(n+1)/2-1))){
				for(int i=1;i<=(k-(n*(n+1)/2-1))/(n-1)+n;i++) cout<<0;
				cout<<endl;
				continue;
			}else{
				for(int i=1;i<=(k-(n*(n+1)/2-1))/(n-1)+n;i++) cout<<0;
				cout<<endl;
				continue;
			}
		}
	}
	return 0;
} 
//我常常追忆过去 
