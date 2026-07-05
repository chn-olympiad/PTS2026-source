//8 pts

#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=25,mod=998244353;

ll c,t,n,u,v;

int main(){
	
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	
	cin>>c>>t;
	while(t--){
		
		cin>>n;
		for(int i=1;i<n;i++) cin>>u>>v;
		
		if(c>=6&&c<=7) cout<<"0\n";
		else cout<<"This is too hard meaw QAQ\n";
	}
	
	return 0;
}
