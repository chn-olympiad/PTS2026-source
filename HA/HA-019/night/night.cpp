#include<bits/stdc++.h>
#define LL long long
using namespace std;
int n,m,c,t,sum1,sum2,a[300],b[300];
void work(){
	scanf("%d%d",&n,&m);
	sum1=sum2=0;
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		sum1^=a[i];
	}
	for(int i=1;i<=m;i++){
		scanf("%d",&b[i]);
		sum2^=b[i];
	}
	if(sum1!=sum2||n<m){
		cout<<"No"<<endl;
		return;
	}
	else{
		cout<<"Yes"<<endl;
		for(int i=m;i<n;i++){
			cout<<rand()%2+1<<' ';
		}
		cout<<endl;
	}
	return;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	srand(time(0));
	while(t--){
		work();
	}
	return 0;
}

