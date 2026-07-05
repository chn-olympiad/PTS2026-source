#include<bits/stdc++.h>
using namespace std;
int n, k, c, T;
int s[114514],ss[114514];
int chk(int st,int ed){
	bool all = 1;
	for(int i=st;i<=ed;i++){
		if(s[i]>ss[i]) return 0;
		if(s[i]!=ss[i]) all = 0;
	}
	return all? 0 : 1;
}
bool sol(){
	for(int i=1;i<(1<<15)-1;i++){
		int pos = 1;
		s[pos] ++;
		while(1){
			if(s[pos] > 1){
				s[pos] = 0;
				s[++pos] ++;
			}else break;
		}
		int ck = 1;
		for(int i=1;i<=15;i++){
			int flg = 1;
			for(int j=i;j<=i+n;j++){
				if(s[j]!=ss[j-i+1]){
					flg = 0;
					break;
				}
			}
			if(flg == 1) {
				ck = 0;
				break;
			}
		}
		if(ck == 1)continue;
		int cnt = 0;
		for(int i=1;i<=15;i++){
			for(int j=i;j<=15;j++){
				cnt+=chk(i,j);
			}
		}
		if(cnt == k)return 1;
	}
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++){
			scanf("%d",&ss[i]);
		}
		if(c <= 5) {
			bool sk = sol();
			if(sk == 0) printf("Impossible\n");
			else{
				int pos;
				for(pos=15;pos>=1;pos--) if(s[pos]==1)break;
				for(int i=15;i>=1;i--) printf("%d",s[i]);
				printf("\n");
			}
		}
		else printf("Impossible\n");
	}
	return 0;
}