#include<bits/stdc++.h>
using namespace std;
#define N 255
int n,m,i,j,k,ans,c,t,flag,a[N],b[N],d[N],res[N],opt[N];
std::deque<int>q;
bool check(deque<int>Q){
	for(int i=1;i<=m;i++) d[i]=Q.front(),Q.pop_front();
	for(int i=1;i<=m;i++) if(b[i]!=d[i]) return 0;
	return 1;
}
void dfs(int k,deque<int>Q){
	if(flag) return;
	if(k>n-m){
		if(check(Q)){
			flag=1;
			for(int i=1;i<=n-m;i++) res[i]=opt[i];
		} 
		return;
	}
	int x,y;
	x=Q.front(),Q.pop_front(),y=Q.front(),Q.pop_front();
	Q.push_back(x^y),opt[k]=1,dfs(k+1,Q);
	Q.pop_back(),Q.push_front(y),Q.push_front(x);
	x=Q.back(),Q.pop_back(),y=Q.back(),Q.pop_back();
	Q.push_front(x^y),opt[k]=2,dfs(k+1,Q);
	Q.pop_front(),Q.push_back(y),Q.push_back(x);
}
void solve1(){
	while(t--){
		scanf("%d%d",&n,&m);
		for(i=1;i<=n;i++) scanf("%d",&a[i]);
		for(i=1;i<=m;i++) scanf("%d",&b[i]);
		while(!q.empty()) q.pop_back();
		for(i=1;i<=n;i++) q.push_back(a[i]);
		flag=0,dfs(1,q);
		if(!flag) puts("No");
		else{
			puts("Yes");
			for(i=1;i<=n-m;i++) printf("%d ",res[i]);
			puts("");
		}
	}
}
void sol1(){
	int res=0;
	for(i=1;i<=n;i++) res^=a[i];
	if(res!=b[1]) puts("No");
	else{
		puts("Yes");
		for(i=1;i<=n-m;i++) printf("1 ");
		puts("");
	}
}
void sol2(){
	int res=0,sum=0; 
	for(i=1;i<=n;i++) res^=a[i];
	if(res!=(b[1]^b[2])){
		puts("No");
		return;
	}
	for(i=1;i<=n;i++){
		sum=0;
		for(j=i;j<=n;j++){
			sum^=a[j];
			if(sum==b[1] || sum==b[2]){
				puts("Yes");
				for(k=1;k<=n-m;k++) printf("1 ");
				puts("");
				return;
			}
		}
	}
	puts("No");
}
void solve2(){
	while(t--){
		scanf("%d%d",&n,&m);
		for(i=1;i<=n;i++) scanf("%d",&a[i]);
		for(i=1;i<=m;i++) scanf("%d",&b[i]);
		sol1();
	}
}
void solve3(){
	while(t--){
		scanf("%d%d",&n,&m);
		for(i=1;i<=n;i++) scanf("%d",&a[i]);
		for(i=1;i<=m;i++) scanf("%d",&b[i]);
		if(m==1) sol1();
		else sol2();
	}
}
void solve4(){
	while(t--){
		scanf("%d%d",&n,&m);
		for(i=1;i<=n;i++) scanf("%d",&a[i]);
		for(i=1;i<=m;i++) scanf("%d",&b[i]);
		int res1=0,res2=0;
		for(i=1;i<=n;i++) res1^=a[i];
		for(i=1;i<=m;i++) res2^=b[i];
		if(res1==res2){
			puts("Yes");
			for(i=1;i<=n-m;i++) printf("1 ");
			puts("");
		}
		else puts("No");
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c<=2) solve1();
	else if(c==3) solve2();
	else if(c>=4 && c<=6) solve3();
	else solve4();
	return 0;
}

/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
