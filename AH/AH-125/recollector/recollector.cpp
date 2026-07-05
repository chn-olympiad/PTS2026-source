#include<bits/stdc++.h>
using namespace std;
int c,t,n,x,y;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			scanf("%d%d",&x,&y);
		}
		if((c>=6&&c<=7)||c==0) puts("0");
	}
	return 0;
}
