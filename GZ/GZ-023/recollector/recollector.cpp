//GZ-023
//毕节梁才学校 罗悦辉 
#include<bits/stdc++.h>
using namespace std;
int T,c;
int n;

/*
到头来，我骗分最少的题，是第一题 
呜呜呜 
*/

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	scanf("%d%d",&c,&T);

	while(T--){
		bool t=true;
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			if(x!=i||y!=i+1) t=false;
		}

		if(t) {
			puts("0");
			continue;
		}

	}

	return 0;
}
