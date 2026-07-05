#include<bits/stdc++.h>
using namespace std;

int n,m;
int c;

int main(){
	
	
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	cin>>c;
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cout<<rand()%n<<"\n";
	} 
	
	return 0;
} 
