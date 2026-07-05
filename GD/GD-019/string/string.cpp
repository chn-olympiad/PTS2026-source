#include<bits/stdc++.h>
#define ll long long
using namespace std;
mt19937 rd(time(0));
const int N=2e5+5;
int n,k;char ch[N];
namespace sub1{
	int s;
	int chk(int t,int m){int cnt=0,fl=0;
		for(int i=0;i<m;i++){
			for(int j=0;j<n;j++)if(i+j>=m){
				break ;
			}else if(((s>>j)^(t>>i+j))&1){
				if((s>>j)&1)cnt+=m-i-j;
				break ;
			}else cnt+=j+1<n,fl|=j==n-1;
		}
		if(fl)return cnt;
		return -1;
	}
	void pri(int t,int m){
		for(int i=0;i<m;i++,t>>=1)putchar((t&1)^'0');
		puts("");
	}
	bool sol(int m){int tmp=(1<<m)-1;
		for(int t=0;t<=tmp;t++)if(chk(t,m)==k)return pri(t,m),1;
		return 0;
	}
	void main(){s=0;
		for(int i=n;i>=1;i--)s=s<<1|(ch[i]-'0');
		for(int i=1;i<=15;i++)if(sol(i))return ;
		puts("Impossible");
	}
}
namespace sub2{int V=2000;
	int a[N],pre[N],f[N];
	void sol(int k,int m){
		int x=pre[k];
		if(x==m){
			for(int i=1;i<=x;i++)putchar('0');
		}else {
			sol(k-a[x],m-x-1);
			putchar('1');
			for(int i=1;i<=x;i++)putchar('0');
		}
	}
	void main(){
		for(int i=1;i<=V;i++){a[i]=0;
			for(int j=1;j<=min(i,n-1);j++)a[i]+=i-j+1;
		}
		memset(f,0x3f,sizeof(f));
		for(int i=n;i<=V;i++)if(a[i]<=k)f[a[i]]=i,pre[a[i]]=i;
		for(int i=1;i<=V;i++){
			for(int j=a[i];j<=k;j++)if(f[j-a[i]]+i+1<f[j])f[j]=f[j-a[i]]+i+1,pre[j]=i;
		}
		if(f[k]<f[k+1])sol(k,f[k]),puts("");
		else puts("Impossible");
	}
}
namespace sub3{
	const int M=2105,V=2000;
	int f[M][M],g[M][M],sum=0;
	void sol(int i,int j,bool p){
//		cerr<<i<<" "<<j<<" "<<p<<" "<<sum<<" "<<sum+(n-1)*(i-n)<<endl;
		if(i==n){
			for(int i=1;i<=n;i++)putchar('1');
			puts("");
			return ;
		}
		if(j==sum+(n-1)*(i-n)){
			for(int i=1;i<=n;i++)putchar('1');
			for(int j=i+1;j<=n;j++)putchar('0');
			puts("");
			return ;
		}
		if(p==1){
			putchar('1');
//			cerr<<f[i][j]<<" "<<sum+(n-1)*(i-n)<<endl;
			if(f[i][j]==1)sol(i-1,j-sum,1);
			else {
				for(int i=1;i<n;i++)putchar('1');
				sol(i-n,j-(sum+(n-1)*(i-n)),0);
			}
		}else {
			putchar('0');
			sol(i-1,j-i,g[i][j]);
		}
	}
	void main(){
		memset(f,-1,sizeof(f)),memset(g,-1,sizeof(g));
		sum=0;
		for(int i=1;i<n;i++)sum+=n-i+1;
		if(sum>k)return puts("Impossible"),void();
		f[n][sum]=0;
		for(int i=n+1;i<M;i++){
			if(sum+(n-1)*(i-n)<=k)f[i][sum+(n-1)*(i-n)]=0;//cerr<<i<<" "<<sum+(n-1)*(i-n)<<endl;;
			for(int j=0;j<=k;j++){
				if(i>=n&&j>=sum+(n-1)*(i-n)&&g[i-n][j-(sum+(n-1)*(i-n))]!=-1){
					f[i][j]=0;
				}
				if(j>=sum&&f[i-1][j-sum]!=-1)f[i][j]=1;
				if(j>=i&&g[i-1][j-i]!=-1)g[i][j]=0;
				if(j>=i&&f[i-1][j-i]!=-1)g[i][j]=1;
			}
//			cout<<f[i][k]<<" "
			if(f[i][k]!=-1){
				sol(i,k,1);
				return ;
			}
			if(g[i][k]!=-1){
				sol(i,k,1);
				return ;
			}
		}
		puts("Impossible");
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d%s",&n,&k,ch+1);	
		if(c<=3)sub1::main();
		else if(c<=6)sub2::main();
		else sub3::main();
	}
	return 0;
}

