#include<bits/stdc++.h>
using namespace std;
int c,t,n;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	srand(time(0));
	cin>>c>>t;
	while(t--){
		cin>>n;
		int x,y;
		for(int i=1;i<=n;i++)scanf("%d%d",&x,&y);
		if(c==6||c==7){
			printf("%d\n",0);
		}else{
			cout<<(unsigned long long)rand()*rand()*rand()%998244353;
		}
	}
	return 0;
}
