#include<bits/stdc++.h>
using namespace std;
const int N=500;
int n,k;
char s[400];
int main(){
	freopen("string2.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		int l=(int)sqrt(k*2);
		if((l+1)*l==k){
			for(int i=1;i<=l;i++)cout<<0;
			cout<<endl;
		}
		if((l+1)*l==k+1){
			for(int i=1;i<l;i++)cout<<0;
			cout<<1<<endl;
		}
		else cout<<"Impossible"<<endl;
	}
    
}
