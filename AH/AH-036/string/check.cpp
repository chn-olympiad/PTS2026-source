#include<bits/stdc++.h>
using namespace std;
const int N=100000;
char c[N];
signed main(){
	cin>>(c+1);
	int l=1;
	int ans=0;
	for(int i=1;i<=strlen(c+1);i++) {
		if(c[i]=='0') ans+=min(6,i-l+1);
		else l=i+1;
	}
	cout<<ans;
}
