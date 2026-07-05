#include<bits/stdc++.h>
#define N 55
#define K 3005
using namespace std;
string a,b;
int n,k,c,ttt;
int dp[K][2],la[K][2],t[K][2],p[K];
bool check(){
	int sum=0,t=0;
	for(int i=0;i<a.size();i++){
		bool fl1=0,fl2=0;
		for(int j=i;j<a.size();j++){
			if(fl1);
			else if((j-i)>=b.size()||a[j]>b[j-i]){
				fl2=1;
				break;
			}else if((j-i)<b.size()&&a[j]<b[j-i])fl1=1;
			if(j-i==b.size()-1&&!fl1&&!fl2)t++,sum--;
			sum++;
		}
	}return t&&(sum==k);
}
void solvea(){
	for(int i=1;i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			a.clear();
			for(int k=0;k<i;k++)a+='0'+((j>>k)&1);
			if(check()){
				cout<<a;
				printf("\n");
				return;
			}
		}
	}printf("Impossible\n");
}void add(int i,int j,int k){
	if(dp[i-p[j]][k]+j+1<dp[i][k|(j>=n)])la[i][k|(j>=n)]=j,dp[i][k|(j>=n)]=dp[i-p[j]][k]+j+1,t[i][k|(j>=n)]=k;
}
void solveb(){
	for(int i=1;i<=3000;i++){dp[i][0]=dp[i][1]=1e9;
		int sum=0;
		for(int j=1;j<=i;j++)sum+=min(n-1,i-j+1);
		p[i]=sum;
	}dp[0][0]=-1;dp[0][1]=1e9;
	for(int i=1;i<=3000;i++){
		for(int j=1;j<=3000&&p[j]<=i;j++){
			add(i,j,0);add(i,j,1);
		}
	}if(dp[k][1]<=3000){
		int u=1;
		while(k){
			for(int i=1;i<=la[k][u];i++)printf("0");
			if(k!=p[la[k][u]])printf("1");
			int tmp=u;u=t[k][u];
			k-=p[la[k][tmp]];
		}printf("\n");
		return;
	}
	printf("Impossible\n");
}
namespace ssss{
int dp[K][75][2][2]={},pr[K][75][2][2]={},ta[K][75][2][2]={},tb[K][75][2][2]={};
void addc(int x,int y,int a,int b,int t){
	int nx=x+y*max(1,t)+p[t],ny=y+max((int)!t,min(t,n-1)),na=(a|(t>=n)),nb=(t!=0),nz=dp[x][y][a][b]+max(1,t);
	if(nx>=K)return;if(ny>=72)return;
	if(dp[nx][ny][na][nb]>nz)dp[nx][ny][na][nb]=nz,pr[nx][ny][na][nb]=t,ta[nx][ny][na][nb]=a,tb[nx][ny][na][nb]=b;
}
void solvec(){
	p[0]=1;
	for(int i=1;i<=3000;i++){
		int sum=0;
		for(int j=1;j<=i;j++)sum+=min(n-1,i-j+1);
		p[i]=sum;
	}for(int i=0;i<=k;i++)for(int t=0;t<=70;t++)for(int j=0;j<2;j++)for(int k=0;k<2;k++)dp[i][t][j][k]=1e9;
	dp[0][0][0][1]=dp[0][0][0][0]=0;
	for(int i=0;i<=k;i++){
		for(int j=0;j<70;j++)for(int pp=0;pp<2;pp++){
			addc(i,j,pp,1,0);addc(i,j,pp,0,0);
			for(int o=n;o+j<200;o++){
				int nx=i+j*o+p[o];
				if(nx>k)break;
				addc(i,j,pp,0,o);
			}
		}
	}int mi=1e6,mi2=0,mi3=0,mi4=1;//cout<<dp[k][56][1][0]<<endl;
	//cout<<p[48]+
	for(int i=0;i<=70;i++)for(int t=0;t<2;t++)if(dp[k][i][1][t]<mi){
		mi=dp[k][i][1][t];
		mi2=i;mi3=t;
	}if(mi<=3e3){//cout<<mi<<endl;
		while(k){
			for(int i=1;i<=pr[k][mi2][mi4][mi3];i++)printf("1");
			if(!pr[k][mi2][mi4][mi3])printf("0");
			int lak=k,l2=mi2,l3=mi3,l4=mi4;//cout<<l2<<" "<<l3<<" "<<k<<" "<<l4<<endl;
			mi2-=max((int)!pr[k][l2][l4][l3],min(n-1,pr[k][l2][l4][l3]));
			mi3=tb[lak][l2][l4][l3];
			mi4=ta[lak][l2][l4][l3];
			k-=max(1,pr[k][l2][l4][l3])*mi2+p[pr[k][l2][l4][l3]];
		}printf("\n");
		return;
	}//cout<<mi<<endl;
	printf("Impossible\n");
}void solved(){

}
}void bukeyi(){
	printf("Impossible\n");
}
void solve(){
	cin>>n>>k>>b;
	if(c<=3)solvea();
	else if(c<=6)solveb();
	else if(c<=9)ssss::solvec();
	else bukeyi();

}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>ttt;
	while(ttt--)solve();
	return 0;
}