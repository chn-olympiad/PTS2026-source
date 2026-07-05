#include <bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N],n,m;
void sol(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i) scanf("%d",&a[i]);
	for(int i=1;i<=m;++i) scanf("%d",&b[i]);
	if(n==m){
		for(int i=1;i<=n;++i) if(a[i]^b[i]){
			printf("No\n"); return ;
		}
		printf("Yes\n\n"); return ;
	}
	for(int S=0;S<(1<<(n-m));++S){
		list<int> q;
		for(int i=1;i<=n;++i) q.push_back(a[i]);
		for(int i=0;i<n-m;++i){
			int s1,s2,opt=(S>>i)&1;
			if(!opt){
				s1=q.front(); q.pop_front();
				s2=q.front(); q.pop_front();
				q.push_back(s1^s2);
			} 
			else{
				s1=q.back(); q.pop_back();
				s2=q.back(); q.pop_back();
				q.push_front(s1^s2);
			}
		}
		int opt=1;
		for(int i=1;i<=m;++i){
			if(q.front()^b[i]){
				opt=0; break;
			}
			else q.pop_front();
		}
		if(opt){
			printf("Yes\n");
			for(int i=0;i<n-m;++i) printf("%d ",((S>>i)&1)+1);
			printf("\n");
			return ;
		}
	}
	printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	int c,T; scanf("%d%d",&c,&T);
	while(T--) sol();
}
