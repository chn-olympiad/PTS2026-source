#include<bits/stdc++.h>
#define lowbit(x) ((x)&-(x))
using namespace std;
const int N=255;
int c,t,n,m,p,sum,a[N],b[N],ans[N],f[N][N][N][2];//内外内，外内外 
bool flag,ok;
deque<int> q,dq;
void dfs(int k){
	if(flag) return;
	if(k>n-m){
		while(!dq.empty()) dq.pop_front();
		ok=1;
		for(int i=1;i<=m;i++){
			if(b[i]!=q.front()) ok=0;
			dq.push_back(q.front());
			q.pop_front();
		}
		q=dq;
		if(!ok) return;
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("%d ",ans[i]);
		flag=1;
		return;
	}
	int x,y;
	ans[k]=1;
	x=q.front();
	q.pop_front();
	y=q.front();
	q.pop_front();
	q.push_back(x^y);
	dfs(k+1);
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	ans[k]=2;
	x=q.back();
	q.pop_back();
	y=q.back();
	q.pop_back();
	q.push_front(x^y);
	dfs(k+1);
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(c<=2){
			while(!q.empty()) q.pop_front();
			for(int i=1;i<=n;i++) q.push_back(a[i]);
			flag=0;
			dfs(1);
			if(!flag) printf("No");
			printf("\n");
		}
		else if(m==1){
			sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
		}
		else if(m==2){
			for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) for(int k=1;k<=n;k++) f[i][j][k][0]=f[i][j][k][1]=0;
			f[1][1][0][0]=f[0][1][1][1]=1;//内外 
			f[0][1][1][0]=f[1][1][0][1]=2;//外内
			for(int s=3;s<=n;s++){
				for(int i=0;i<=s;i++){
					for(int j=0;i+j<=s;j++){
						int k=s-i-j;
						for(auto l:{0,1}){
							if(i>=2) f[i][j][k][l]|=f[i-2][j][k+1][l];
							if(k>=2) f[i][j][k][l]|=f[i+1][j][k-2][l];
						}
					}
				}
				for(int i=0;i<=s;i++){
					int j=s-i;
					f[i][j][0][0]|=f[0][i][j][1];
					f[0][i][j][1]|=f[i][j][0][0];
					f[0][i][j][0]|=f[i][j][0][1];
					f[i][j][0][1]|=f[0][i][j][0];
				}
			}
			for(int i=1;i<=n;i++) a[i]^=a[i-1];
			if(a[n]!=(b[1]^b[2])){
				printf("No\n");
				continue;
			}
			flag=0;
			for(int i=1;i<=n;i++){
				for(int j=i;j<=n;j++){
					if((a[j]^a[i-1])==b[1]&&(f[i-1][j-i+1][n-j][1]&1)) flag=1;
					if((a[j]^a[i-1])==b[2]&&(f[i-1][j-i+1][n-j][1]&2)) flag=1;
				}
			}
			if(flag){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
		}
		else printf("No\n");
	}
	return 0;
}
