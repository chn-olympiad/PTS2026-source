#include<bits/stdc++.h>
using namespace std;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(NULL));
	int c,T; cin>>c>>T;
	while(T--){
		cout<<rand()%10+1<<"\n";
	}
	return 0;
}
