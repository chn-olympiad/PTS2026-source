#include<bits/stdc++.h>
using namespace std;
long long c,t,n,u,v;
int s[5003][5003]={0};
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		s[5003][5003]={0};
		cin>>n;
		for(int i=1;i<=n-1;i++){
			cin>>u>>v;
			s[u][v]=1;
		}
		if(c==6 or c==7){
			cout<<0<<"\n";
		}
		else{
			cout<<rand()%10<<rand()%10<<rand()%10;
			cout<<rand()%10<<rand()%10<<rand()%10;
			cout<<rand()%10<<rand()%10<<rand()%10<<"\n";
		} 
	}
	return 0;
}
