#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e2+10;
int n,m,fw,T,a[MAXN],b[MAXN],tot,c[MAXN],f[MAXN];
deque<int> q;
int pd(){
	for(int i=1;i<=n;i++) q.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(c[i]==1){
			int x=q.front();
			q.pop_front();
			int y=q.front();
			q.pop_front();
			q.push_back(x^y);
		}else{
			int x=q.back();
			q.pop_back();
			int y=q.back();
			q.pop_back();
			q.push_front(x^y);
		}
	}
	int cnt=0;
	while(!q.empty()) f[++cnt]=q.front(),q.pop_front();
	for(int i=1;i<=m;i++) if(f[i]!=b[i]) return 0;
	return 1;
//	for(int i=1;i<=m;i++){
//		int w=0,Flg=0;
//		for(int j=i;j<=m;j++){
//			if(f[++w]!=b[j]){
//				Flg=1;
//				break;
//			}
//		}
//		for(int j=1;j<i;j++){
//			if(f[++w]!=b[j]){
//				Flg=1;
//				break;
//			}
//		}
//		if(!Flg) return 1;
//	}
//	return 0;
}
int dfs(int x){
	int flg=0;
	if(x>n-m) return pd();
	c[x]=1,flg|=dfs(x+1);
	if(flg) return 1;
	c[x]=2,flg|=dfs(x+1);
	return flg;
}
void work(){
	scanf("%d%d",&n,&m),tot=0;
	for(int i=1;i<=n;i++) scanf("%d",&a[i]),tot^=a[i];
	for(int i=1;i<=m;i++) scanf("%d",&b[i]);
	if(n-m<=18){
		if(dfs(1)){
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("%d ",c[i]);
			puts("");
		}else puts("No");
		return;
	}
	if(m==1){
		if(tot==b[1]){
			puts("Yes");
			for(int i=1;i<=n-1;i++) printf("1 ");
			puts("");
		}else puts("No");
		return;
	}
	if(m==2){
		int Sum=0;
		for(int i=1;i<n;i++){
			Sum^=a[i];
			if((Sum==b[1]&&(tot^Sum)==b[2])||(Sum==b[2]&&(tot^Sum)==b[1])){
//				cout<<Sum<<" "<<(tot^Sum)<<endl;
				puts("Yes");
				for(int j=1;j<i;j++) printf("1 ");
				for(int j=i+2;j<=n;j++) printf("2 ");
				puts("");
				return;
			}
		}
		puts("No");
		return;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&fw,&T);
	while(T--) work();
	return 0;
}
