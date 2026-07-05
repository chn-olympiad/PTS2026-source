#include<bits/stdc++.h>
using namespace std;
const int inf=1e9;
int c,t,n,kk;
char s[51];
int b[52],a[52],f[52],g0[52],g1[52],q[52][2],cha[52][2];//ij表示前i位匹配i+1位为j的 f严格小的个数 g表示下一个放1/0的贡献 q表示最大的相等 cha表示新增加的严格小个数 
void init(int x,int &qq,int &ccha){
	qq=ccha=0;
	int op=a[x];
	if(x==n+1)a[x]=-1;
	for(int i=x;i>=1;--i){
		bool flag1=true,flag2=true;
		for(int j=x-i+1,k=1;j<=x;++j,++k){
			if(b[j]!=a[k])flag2=false;
			if(b[j]>a[k]){
				flag1=false;
			}else if(b[j]<a[k]&&flag1){
				if(qq==0)ccha++; 
				break;
			}
		}
		if(flag2)qq=max(qq,i);
	}
	a[x]=op;
}
void init1(int x,int &ff,int &gg0,int &gg1){
//	cout<<"INIT1"<<x<<' '<<b[0]<<' '<<b[1]<<' '<<b[2]<<' '<<b[3]<<endl;
	ff=gg0=gg1=0;
	for(int i=x;i>=1;--i){
		bool flag1=true,flag2=true;
		for(int j=x-i+1,k=1;j<=x;++j,++k){
			if(b[j]!=a[k])flag2=false;
			if(b[j]>a[k]){
				flag1=false;
			}else if(b[j]<a[k]&&flag1){
				ff++;
				break;
			}
		}
		if(flag2&&i<n-1&&a[i+1]==1){
			gg1++;
		}
		if(flag2&&i<n-1&&a[i+1]==0)gg0++;
		if(flag2&&i==n-1&&a[i+1]==1)gg0++;
	}
}
void sol0(){
//	cout<<"DOL0"<<endl;
	int r[2005];
	int dp[2005][2005];
	memset(r,0,sizeof(r));
	for(int i=0;i<=kk;++i){
		for(int j=0;j<=kk;++j)dp[i][j]=1e9;
	}
	dp[kk][0]=0;
	int nw=n*(n+1)/2-1;
	bool flag=false;
	for(int i=0;i<=kk;++i){
		r[i]=(i<n)?(i*(i+1)/2):i*(n-1)-(n-2)*(n-1)/2;
	}
	for(int i=kk;i>=1;--i){
		if(i==n-1)dp[i][0]=inf;
		for(int j=0;j<=kk;++j){
			for(int k=0;k*r[i]+j<=kk;++k){
				dp[i-1][k*r[i]+j]=min(dp[i-1][k*r[i]+j],dp[i][j]+k*(i+1));
			}
		}
	}
//	for(int i=1;i<=10;++i)cout<<n<<' '<<r[i]<<endl;
	if(dp[0][kk]<inf){
		cout<<dp[0][kk]-1<<endl;
		int ans[2005],tp;
		memset(ans,0,sizeof(ans));
		int mxn=kk,nwa=dp[0][kk];
		for(int i=1;i<=mxn;++i){
			bool fgg=1;
			for(int j=0;j<=kk&&fgg;++j){
				for(int k=0;k*r[i]<=kk&&fgg;++k){
					if(dp[i][kk-k*r[i]]==nwa-k*(i+1)){
						for(int df=1;df<=k;++df)ans[++tp]=df;
						nwa-=k*(i+1),kk-=k*r[i];
					}
				}
			}
		}	
		for(int i=1;i<=tp;++i){
			for(int j=1;j<=ans[i];++j)putchar('0');
			if(i!=tp)putchar('1');
		}
		putchar('\n');
	}else{
		puts("Impossible");
	}
}
bitset<2005> dp[102][51][64][2];//当前位置 匹配长度 严格小于个数 是否已经包含为子串
void sol1(){ 
	while(t--){
		memset(dp,0,sizeof(dp));
		dp[0][0][0][0][0]=1;
		scanf("%d%d",&n,&kk);
		scanf("%s",s+1);
		bool fl=1;
		for(int i=1;i<=n;++i){
			a[i]=s[i]-'0';
			if(a[i]!=0)fl=0;
		}
//		if(fl==1){
//			sol0();
//			continue;
//		}
		for(int i=0;i<=n;++i){
			for(int j=1;j<=i;++j)b[j]=a[j];
			b[i+1]=0;
			init(i+1,q[i][0],cha[i][0]);
			b[i+1]=1;
			init(i+1,q[i][1],cha[i][1]);	
			init1(i,f[i],g0[i],g1[i]);
		}
//		for(int i=0;i<=n;++i){
//			cout<<"INIT"<<i<<endl;
//			cout<<f[i]<<' '<<g[i]<<' '<<q[i][0]<<' '<<cha[i][0]<<' '<<q[i][1]<<' '<<cha[i][1]<<endl;
//		}
		bool flag=true;
		int ansi=0,ansj=0,ansk=0,ansl=1;
		for(int i=0;i<=100&&flag;++i){//当前位置 
			for(int j=0;j<=n&&flag;++j){//匹配长度 
				for(int k=0;k<=63&&flag;++k){//严格小于个数 
					if(dp[i][j][k][1][kk]==1){
						ansi=i,ansj=j,ansk=k;
						flag=false;
						continue;
					}
					for(int l=0;l<=1;++l){
						for(int ou=0;ou<=1;++ou){
							int yiwei=k,nwj=j,nwk=k,nwl=l;
							if(n>1&&ou<=a[1])yiwei++;
							if(n==1&&ou<a[1])yiwei++;
							yiwei+=f[j];
							if(ou==0)yiwei+=g0[j];
							yiwei+=g1[j];
							nwj=q[j][ou];
							nwk+=cha[j][ou];
							if(nwj==n)nwl=1;
							dp[i+1][nwj][nwk][nwl]|=(dp[i][j][k][l]<<yiwei);
						}
					}
				}
			}
//			cout<<"I="<<i<<endl;
		}
		if(ansi==0)puts("Impossible");
		else{
			char ans[105];
			int tp=0;
			for(int i=ansi-1;i>=0;--i){
				bool flag2=true;
				for(int j=0;j<=n&&flag2;++j){//匹配长度 
					for(int k=0;k<=63&&flag2;++k){//严格小于个数
						for(int l=0;l<=1;++l){
							for(int ou=0;ou<=1;++ou){
								int yiwei=k,nwj=j,nwk=k,nwl=l;
								if(n>1&&ou<=a[1])yiwei++;
								if(n==1&&ou<a[1])yiwei++;
								yiwei+=f[j];
								if(ou==0)yiwei+=g0[j];
								yiwei+=g1[j];
								nwj=q[j][ou];
								nwk+=cha[j][ou];
								if(nwj==n)nwl=1;
								if(i+1==ansi&&nwj==ansj&&nwk==ansk&&nwl==ansl&&dp[i][j][k][l][kk-yiwei]){
									flag2=false;
									ans[++tp]=ou+'0';
									ansi=i,ansj=j,ansk=k,ansl=l,kk-=yiwei;
								}
							}
						}
					}
				}
			}
			for(int i=tp;i>=1;--i)printf("%c",ans[i]);
			puts("");
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c<=12)sol1();
//	else sol2();
	return 0;
}
/*
0 1
4 20
1100
*/
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
