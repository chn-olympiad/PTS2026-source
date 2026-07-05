#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int C,T,n,k;
char in[505];
namespace T1{
	bool p[505],p1[505];
	void work(){
		int K=k;
		for(int i=0;i<n;++i)p[i]=in[i]-'0';
		for(int len=n;len<=15;++len){
			for(int i=0;i<(1<<len);++i){
				for(int j=0;j<len;++j)p1[j]=(i&(1<<j));
				bool pd=0;int pd0,cnt=0;
				for(int j=0;j<len;++j){
					pd0=0;
					for(int k=0;j+k<len;++k){
						if(pd0==0&&k<n&&p[k]!=p1[j+k])pd0=(p[k]>p1[j+k]?1:-1);
						if(pd0==0&&k==n-1)pd=1;
						if((pd0==0&&k<n-1)||pd0==1)++cnt;
					}
				}
				if(pd&&cnt==K){for(int j=0;j<len;++j)cout<<p1[j];cout<<'\n';return; }
			}
		}
		cout<<"Impossible\n";
	}
}
namespace T2{
	int w[2005],st[2005],top;
	int mi[2005][2],fr[2005][2];
	void work0(){
		memset(mi,63,sizeof(mi));mi[0][0]=0;
		for(int i=k;i;--i){
			w[i]=0;
			for(int j=1;j<=min(i,n-1);++j)
			w[i]+=i-j+1;
			for(int p=0;p<2;++p)
			for(int j=w[i];j<=k;++j)
			if(mi[j][p]>mi[j-w[i]][p]+i+1)mi[j][p]=mi[j-w[i]][p]+i+1,fr[j][p]=i;
			if(i>=n){
				for(int j=w[i];j<=k;++j)
				if(mi[j][1]>mi[j-w[i]][0]+i+1)mi[j][1]=mi[j-w[i]][0]+i+1,fr[j][1]=-i;
			}
		}
		if(mi[k][1]==mi[0][1])cout<<"Impossible\n";
		else{
			int x=k,lx;bool p=1;top=0;
			while(x){
				lx=x,st[++top]=abs(fr[x][p]),x-=w[abs(fr[x][p])],p=(fr[lx][p]<0);
			}
			for(int i=1;i<=top;++i){
				for(int j=0;j<st[i];++j)cout<<0;
				cout<<"1\n"[i==top];
			}
		}
	}
	struct nd{
		int x,y,lx,ly,tp;
		bool p,z,lz,p1;
	}dp[2005][2005][2];
	void chmax(nd &a,nd &b,int t){
		if(!b.p)return;
		if(!a.p||(!a.p1&&(t==1||b.p1)))a.p=1,a.p1=(t==1||b.p1),a.lx=b.x,a.ly=b.y,a.lz=b.z,a.tp=t;
	}
	//0:加一个0
	//1:加k个1
	//2:加1个1 
	void out(int x,int y,bool z){
		if(!x)return;
		auto A=dp[x][y][z];
		out(A.lx,A.ly,A.lz);
		switch(A.tp){
			case 0:cout<<0;break;
			case 1:
				for(int i=1;i<=n;++i)cout<<1;
				break;
			case 2:cout<<1;break;
		}
	}
	void work1(){
		memset(dp,0,sizeof(dp));
		dp[0][0][0].p=1;
		for(int i=1;i<=k;++i){
			for(int j=1;j<=k;++j){
				for(int p=0;p<2;++p)
				dp[i][j][p].x=i,dp[i][j][p].y=j,dp[i][j][p].z=p;
				if(j-i>=0){
					chmax(dp[i][j][0],dp[i-1][j-i][0],0);
					chmax(dp[i][j][0],dp[i-1][j-i][1],0);
				}
				int tg=(i*2-n)*(i-1-(i-n+1)+1)/2+(n-1);
				if(i>=n&&j>=tg)chmax(dp[i][j][1],dp[i-n][j-tg][0],1);
				if(i>=n&&j>=(n-1))chmax(dp[i][j][1],dp[i-1][j-(n-1)][1],2);
			}
			if(dp[i][k][0].p1)return out(i,k,0),cout<<'\n',void();
			if(dp[i][k][1].p1)return out(i,k,1),cout<<'\n',void();
		}
		cout<<"Impossible\n";
	}
	int p;
	void out1(int x,int y,int z){
		if(!x)return;
		auto A=dp[x][y][z];
		cout<<x<<" "<<y<<" "<<A.tp<<'|';
		out1(A.lx,A.ly,A.lz);
		switch(A.tp){
			case 0:
				for(int i=A.lx+1;i<=x;++i)cout<<0;
				break;
			case 1:
				for(int i=A.lx+1;i<=x-(n-p);++i)cout<<0;
				for(int i=0;i<n-p;++i)cout<<1;
				break;
			case 2:
				for(int i=A.lx+1;i<x;++i)cout<<0;
				cout<<1;break;
		}
	}
	void work01(){
		memset(dp,0,sizeof(dp));
		p=0;
		while(in[p]=='0')++p;//前p个是0，后n-p个是1
		dp[0][0][0].p=1;
		for(int i=1;i<=k;++i){
			for(int j=1;j<=k;++j){
				for(int p=0;p<2;++p)
					dp[i][j][p].x=i,dp[i][j][p].y=j,dp[i][j][p].z=p;
				for(int x=1;x<=i&&x*(x+1)/2<=j;++x){
					chmax(dp[i][j][1],dp[i-x][j-x*(x+1)/2][0],0);
					if(i-x-1>=0){
						chmax(dp[i][j][0],dp[i-x-1][j-x*(x+1)/2][0],2);
						chmax(dp[i][j][0],dp[i-x-1][j-x*(x+1)/2][1],2);
					}
					if(i-x-(n-p)>=0&&x>=p){
						int tg=x*(x+1)/2+(n-p-1)+(x-p)*(n-p);
						if(j>=tg)
						chmax(dp[i][j][0],dp[i-x-(n-p)][j-tg][0],1);
					}
				}
			}
			if(dp[i][k][0].p1)return out1(i,k,0),cout<<'\n',void();
			if(dp[i][k][1].p1)return out1(i,k,1),cout<<'\n',void();
		}
		cout<<"Impossible\n";
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>in;
		if(C<=3)T1::work();
		else if(C<=6)T2::work0();
		else if(C<=9)T2::work1();
		else if(C<=12)T2::work01();
	}
	return 0;
}/* 
4*3/2
*/
