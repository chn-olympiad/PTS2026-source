#include<bits/stdc++.h>
#include<cstdio>
using namespace std;
//bool TaskO = false;
//void taskO(int s,int t,int r){
//	
//}
const int N = 100005; 
int c,n,m,cnt[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
//	if(c >= 3 && c<= 11)
//		TaskO = true;
	scanf("%d",&n);
	for(int i = 1;i < n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		cnt[u]++;cnt[v]++;
	}
	int suproot = 0;
	if(c == 1)	for(int i = 1;i <= n;i++)	if(cnt[i] != 1)	suproot = i;
	scanf("%d",&m);
	while(m--){
		int s,t,a,b,r;
		scanf("%d%d%d%d%d",&s,&t,&a,&b,&r);
		if(c == 1){
			if(s == t && s == suproot)
				printf("1\n"); 
			else if(s == suproot || t == suproot){
				if(a == 0){
					if(b == 0){
						if(r >= 2)	printf("1\n");
						else	printf("0\n");
					}
					else{
						if(r >= 2)	printf("2\n");
						else	printf("1\n");
					}
				}
				else{
					if(b == 0){
						if(r >= 2)	printf("2\n");
						else	printf("1\n"); 
					}
					else{
						if(r >= 2)	printf("4\n");
						else	 printf("2\n");
					}
				}
			}
			else{
				if(a == 0){
					if(b == 0){
						if(r >= 3)	printf("1\n");
						else	printf("0\n");
					}
					else{
						if(r >= 3)	printf("3\n");
						else if(r == 2)	printf("2\n"); 
						else	printf("1\n");
					}
				}
				else{
					if(b == 0){
						if(r >= 3)	printf("3\n");
						else if(r == 2)	printf("2\n");
						else	printf("1\n"); 
					}
					else{
						if(r >= 3)	printf("9\n");
						else if(r == 2)	printf("7\n");
						else	 printf("3\n");
					}
				}
			}
			continue;
		}
//		if(TaskO)
//			taskO(s,t,r);
	}
	return 0;
}
