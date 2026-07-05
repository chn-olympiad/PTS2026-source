//SN-1012 刘昱辰 西安市铁一中学
#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(n>log2(k)) cout<<s<<endl;
		else cout<<"Impossible"<<endl;
	}
	return 0;
}

