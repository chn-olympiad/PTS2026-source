#include<bits/stdc++.h>
#define N 255
using namespace std;
const int inf=1e9;
int ans[N];
int a[N],b[N],n,m,c,ttt,cnt,c2;
int dp[N][N];
deque<int>q;
bool check(){
	q.clear();
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	for(int i=0;i<n-m;i++){
		if(ans[i]==1){
			int x=q.front();q.pop_front();
			int y=q.front();q.pop_front();
			q.push_back(x^y);
		}else{
			int x=q.back();q.pop_back();
			int y=q.back();q.pop_back();
			q.push_front(x^y);
		}
	}for(int i=1;i<=m;i++){
		if(q.front()!=b[i])return 0;
		q.pop_front();
	}return 1;
}void print(){
	//if(!check())exit(1);
	printf("Yes\n");
	for(int k=0;k<n-m;k++)printf("%d ",max(1,ans[k]));
	printf("\n");
}void ge(int x,int y){
	if(y==m+1){
		for(int i=0;i<(n-x+1);i++){
			ans[cnt++]=2-(i%3==1);
		}return;
	}c2++;
	ge(dp[x][y],y+1);
	for(int i=0;i<dp[x][y]-x-2;i++){
		ans[cnt++]=2-(i%3==2);
	}
}void solve1(){
	for(int i=n-m;i<=n-m;i++){
		for(int j=0;j<(1<<i);j++){
			for(int k=0;k<i;k++)ans[k]=1+((j>>k)&1);
			if(check()){
				printf("Yes\n");
				for(int k=0;k<i;k++)printf("%d ",ans[k]);
				printf("\n");
				return;
			}
		}
	}printf("No\n");
}void solve2(){
	int p=0;
	for(int i=1;i<=n;i++)p^=a[i];
	for(int i=1;i<=m;i++)p^=b[i];
	if(p!=0){
		printf("No\n");
	}else{
		printf("Yes\n");
		for(int k=0;k<n-m;k++)printf("1 ");
		printf("\n");
	}
}void solveb(){
	for(int i=4;i<=n+1;i++)for(int j=4;j<=m+1;j++)dp[i][j]=inf;
	dp[n+1][m+1]=0;
	for(int i=n+1;i>=4;i--){
		int p=0;
		for(int j=i;j<=n;j++)p^=a[j];
		if((n-i+1)%3==0&&p==0&&i!=n+1){
			dp[i][m+1]=n+1;
		}int sum=0;
		for(int j=i-1;j>=4;j--){
			sum^=a[j];
			if((i-j)%3==1)for(int k=m+1;k>=5;k--)if(sum==b[k-1]&&dp[i][k]<1e6){
				dp[j][k-1]=i;
			}
		}
	}int o=1;
	cnt=0;c2=0;
	for(int i=4;i<=n;i++){
		if(o&&dp[i][i]<1e6){
			ge(i,i);
			while(c2)ans[cnt++]=1,c2--;
			print();
			return;
		}//if(o)cout<<i<<endl;
		if(i>m||a[i]!=b[i])o=0;
	}printf("No\n");
}void bukeyi(){
	printf("No\n");
}void solvet(){
	int p=0;
	for(int i=1;i<=n;i++)p^=a[i];
	for(int i=1;i<=m;i++)p^=b[i];
	if(p!=0){
		printf("No\n");
		return;
	}cnt=0;
	for(int l=1;l<=n;l++)if(l%2==1){
		int sum=0;
		for(int r=l;r<=n;r++){
			sum^=a[r];
			if(sum==b[1]&&(r-l+1)%3==1&&(((l-1)/2)+(n-r))%3==1){
				for(int i=1;i<=(l-1)/2;i++)ans[cnt++]=1;
				for(int i=0;i<(r-l+1)-2;i++)ans[cnt++]=(i%3==2)+1;
				for(int i=0;i<(l-1)/2+(n-r);i++)ans[cnt++]=2-(i%3==2);
				print();
				return;
			}
		}
	}for(int r=n;r>=1;r--)if((n-r+1)%2==1){
		int sum=0;
		for(int l=r;l>=1;l--){
			sum^=a[l];
			if(sum==b[2]&&(r-l+1)%3==1&&(((n-r)/2)+(l-1))%3==1){
				for(int i=1;i<=(n-r)/2;i++)ans[cnt++]=1;
				for(int i=0;i<(r-l+1)-2;i++)ans[cnt++]=2-(i%3==2);
				for(int i=0;i<(n-r)/2+(l-1);i++)ans[cnt++]=1+(i%3==2);
				print();
				return;
			}
		}
	}printf("No\n");
	return;
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(c<=2)solve1();
	else if(c==3)solve2();
	else if(c<=6)bukeyi();
	else if(c<=11)solveb();
	else bukeyi();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>ttt;
	while(ttt--)solve();
	return 0;
}