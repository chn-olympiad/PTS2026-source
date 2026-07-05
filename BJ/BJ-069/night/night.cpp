#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename T>
void chkmx(T &x,const T y){if(x<y)x=y;}
template<typename T>
void chkmn(T &x,const T y){if(y<x)x=y;}
#define pu push_back
#define rsz resize
const int N=255;
int a[N],b[N],n,m;
void work1(){
	deque<int> q;
	for(int i=0;i<(1<<n-m);i++){
		q.clear();
		for(int j=1;j<=n;j++) q.push_back(a[j]);
		for(int j=0;j<n-m;j++){
			if(i>>j&1){
				int x=q.back();
				q.pop_back();
				x^=q.back();
				q.pop_back();
				q.push_front(x);
			}else{
				int x=q.front();
				q.pop_front();
				x^=q.front();
				q.pop_front();
				q.push_back(x);
			}
		}
		int f=1;
		for(int j=1;j<=m;j++){
			if(q.front()!=b[j]){f=0;break;}
			q.pop_front();
		}
		if(f){
			printf("Yes\n");
			for(int j=0;j<n-m;j++) printf("%d ",(i>>j&1)+1);
			printf("\n");
			return;
		}
	}
	printf("No\n");
}

void work2(){
	int x=b[1];
	for(int i=1;i<=n;i++) x^=a[i];
	if(x) printf("No\n");
	else {printf("Yes\n");for(int i=1;i<n;i++) printf("1 ");printf("\n");}
}
int pre[N];
void mk(int l,int r){
	
}
void work3(){
	int f=1;
	for(int i=1;i<=n;i++) pre[i]=pre[i-1]^a[i];
	if(pre[n]^b[1]^b[2]){printf("No\n");printf("\n");return;}
	for(int l=1;l<n;l++) for(int r=l;r<=n;r++){
		if((r-l+1)%3==0) continue;
		if((n-r+l-1)%3==0) continue;
		if((pre[r]-pre[l-1])==b[1]||(pre[r]-pre[l-1])==b[2]) f=1;
	}
	if(!f) {printf("No\n");printf("\n");}
	else {printf("Yes\n");for(int i=1;i<n;i++) printf("1 ");printf("\n");}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T,Tid;scanf("%d%d",&Tid,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(Tid<=2) work1();
		else if(m==1) work2();
		else if(m==2) work3();
		else work2();
	}
	return 0;
}