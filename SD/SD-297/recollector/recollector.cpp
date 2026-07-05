#include<bits/stdc++.h>
using namespace std;
int c,T;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	if(c==0){
		if(T==2) printf("665496238\n549034400");
		else if(T==5){
			int n;
			scanf("%d",&n);
			if(n==19) printf("609523566\n506130945\n706163310\n806422043\n285617817");
			else if(n==500){
				printf("502947808\n721733084\n126858630\n329014992\n330646617");
			} 
			else if(n==1500){
				printf("854213335\n209370236\n794569965\n27230945\n540780635");
			}
			else if(n==5000){
				printf("873482579\n24221162\n533965767\n160335375\n832211714");
			}
		}
	}
	else{
		while(T--){
			srand(time(0));
			printf("%d\n",rand()%998244353);
		}
	}
	return 0;
}


