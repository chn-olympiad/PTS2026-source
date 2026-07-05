#include<bits/stdc++.h>
#define ll long long
#define vi vector<int>
#define fr(i,a,b) for(int i=a;i<=b;i++)
#define rf(i,a,b) for(int i=a;i>=b;i--)
#define NO {puts("No");return;}
char Begin;
int read(){
	int num=0;
	char ch;ch=getchar();
	while(ch<48||ch>57)ch=getchar();
	while(ch>47&&ch<58){
		num=(num<<1)+(num<<3)+(ch^48);
		ch=getchar();
	}return num;
}
using namespace std;
const int N=255;
int c[N][2];
int tid,n,m;
ll a[N],b[N];
ll s[N],A,B;
int f[N][N],g[N][N];
bool visf[N][N][N];
bool visg[N][N][N];
bool flag;
int d[N][3],st;
int D[N][3],St;
int TT;
void output(){
	puts("Yes");TT++;
	fr(i,1,st){
		while(d[i][1]+d[i][2]>1){
			if(d[i][1]>1){
				d[i][1]-=2;
				d[i][2]+=1;
				printf("1 ");
			}
			if(d[i][2]>1){
				d[i][2]-=2;
				d[i][1]+=1;
				printf("2 ");
			}
		}
	}
	rf(i,St,1){
		while(D[i][1]+D[i][2]>1){
			if(D[i][1]>1){
				D[i][1]-=2;
				D[i][2]+=1;
				printf("1 ");
			}
			if(D[i][2]>1){
				D[i][2]-=2;
				D[i][1]+=1;
				printf("2 ");
			}
		}
	}
	printf("\n");
}
void solvepre(int x,int l,int r){
	if(l>r+1)return;
	if(visf[x][l][r])return;
	visf[x][l][r]=1;
	if(x==0){
		if(l<=r)return;
		flag=1,output();
		return;
	}
	if(l>r)return;
	fr(i,l,r-1){
		int S=s[r]^s[i-1];
		if(S!=b[x])continue;
		int u=0,v=r-i+1;
		u+=v/2,v&=1;
		if(c[u][v])continue;
		st++;
		d[st][1]=0,d[st][2]=r-i+1;
		solvepre(x-1,l,i-1);st--;
		if(flag)return;
	}
}
void solvesuf(int x,int l,int r){
	if(visg[x][l][r])return;
	visg[x][l][r]=1;
	if(l>r+1)return;
	if(x==m+1){
		if(l<=r)return;
		flag=1,output();
		return;
	}
	if(l>r)return;
	fr(i,l+1,r){
		int S=s[i]^s[l-1];
		if(S!=b[x])continue;
		int u=i-l+1,v=0;
		u+=v/2,v&=1;
		if(c[u][v]!=1)continue;
		st++;
		d[st][1]=i-l+1,d[st][2]=0;
		solvesuf(x+1,i+1,r);st--;
		if(flag)return;
	}
}
int tt;
void work(){
	flag=0,tt++;
	if(tt+TT==10)
		printf("");
	n=read(),m=read(),A=B=0;
	fr(i,1,n)a[i]=read(),A^=a[i];
	fr(i,1,m)b[i]=read(),B^=b[i];
	fr(i,1,n)s[i]=s[i-1]^a[i];
	fr(i,0,m+1)fr(l,0,n+1)fr(r,0,n+1)
		visf[i][l][r]=visg[i][l][r]=0;
	if(A!=B)NO;
	if(n==m){
		fr(i,1,n)if(a[i]!=b[i])NO;
		puts("Yes\n"),TT++;return;
	}
	if(m==1){
		puts("Yes");TT++;
		fr(i,1,n-m)printf("1 ");
		puts("");return;
	}
	fr(i,0,n+1)fr(j,0,m+1)f[i][j]=g[i][j]=j;
	rf(i,n,1)rf(j,m,1)if(a[i]==b[j])f[i][j]=f[i+1][j+1];
	fr(i,1,n)fr(j,1,m)if(a[i]==b[j])g[i][j]=g[i-1][j-1];
	fr(i,1,m)fr(l,0,n){
		if(f[l+1][i+1]<m)continue;
		fr(r,l+1,n+1){
			int S=s[l]^s[n]^s[r-1];
			if(S!=b[i])continue;
			int u=l,v=n-r+1;
			u+=v/2,v&=1;
			if(c[u][v])continue;
			if(f[l+1][i+1]==m+1){
				st=1,St=0;
				d[1][1]=l,d[1][2]=n-r+1;
				solvepre(i-1,l+m-i+1,r-1);
				if(flag)return;
			}
			if(f[l+1][i+1]==m){
				st=1,St=1;
				d[1][1]=l,d[1][2]=n-r+1;
				fr(p,l+m-i,r-1){
					int sum=s[p]^s[l+m-i-1];
					if(sum!=b[m])continue;
					int u=0,v=p-(l+m-i)+1;
					if(v==1)continue;
					u+=v/2,v&=1;
					if(c[u][v]!=1)continue;
					D[1][1]=0,D[1][2]=p-(l+m-i)+1;
					solvepre(i-1,p+1,r-1);
					if(flag)return;
				}
			}
		}
	}
	fr(i,1,m)fr(r,1,n+1){
		if(g[r-1][i-1]>1)continue;
		fr(l,0,r-1){
			int S=s[l]^s[n]^s[r-1];
			if(S!=b[i])continue;
			int u=l,v=n-r+1;
			u+=v/2,v&=1;
			if(c[u][v]!=1)continue;
			if(g[r-1][i-1]==0){
				st=1,St=0;
				d[1][1]=l,d[1][2]=n-r+1;
				solvesuf(i+1,l+1,r-i);
				if(flag)return;
			}
			if(g[r-1][i-1]==1){
				st=1,St=1;
				d[1][1]=l,d[1][2]=n-r+1;
				fr(p,l+1,r-i+1){
					int sum=s[p-1]^s[r-i+1];
					if(sum!=b[1])continue;
					int u=r-i+1-p+1,v=0;
					if(v==1)continue;
					u+=v/2,v&=1;
					if(c[u][v])continue;
					D[1][2]=0,D[1][1]=r-i+1-p+1;
					solvesuf(i+1,l+1,p-1);
					if(flag)return;
				}
			}
		}
	}
	if(m==2){
		fr(l,0,n)fr(r,l+2,n+1){
			if(r-l-1<1)continue;
			st=2,St=0;
			int S1=s[l]^s[n]^s[r-1];
			int S2=s[r-1]^s[l];
			int u=l,v=n-r+1;
			u+=v/2,v&=1;
			if(c[u][v]==0){
				int U=0,V=r-l-1;
				U+=V/2,V&=1;
				if(c[U][V]==1){
					if(S1==b[1]&&S2==b[2]){
						d[1][1]=l,d[1][2]=n-r+1;
						d[2][1]=0,d[2][2]=r-l-1;
						return output();
					}
				}
				if(c[U][V]==0){
					if(S1==b[2]&&S2==b[1]){
						d[1][1]=l,d[1][2]=n-r+1;
						d[2][1]=0,d[2][2]=r-l-1;
						return output();
					}
				}
			}
			if(c[u][v]==1){
				int U=r-l-1,V=0;
				U+=V/2,V&=1;
				if(c[U][V]==1){
					if(S1==b[1]&&S2==b[2]){
						d[1][1]=l,d[1][2]=n-r+1;
						d[2][1]=r-l-1,d[2][2]=0;
						return output();
					}
				}
				if(c[U][V]==0){
					if(S1==b[2]&&S2==b[1]){
						d[1][1]=l,d[1][2]=n-r+1;
						d[2][1]=r-l-1,d[2][2]=0;
						return output();
					}
				}
			}
		}
	}
	puts("No");
}
char End;
int main(){
	cerr<<(&End-&Begin)/1024/1024<<endl;
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c[0][0]=-1,c[0][1]=1;
	c[1][0]=0,c[1][1]=-1;
	c[2][0]=1,c[2][1]=0;
	fr(i,3,250){
		if(i&1){
			c[i][0]=c[i/2][1];
			c[i][1]=c[i/2+1][1];
		}else{
			c[i][0]=c[i/2][0];
			c[i][1]=c[i/2+1][0];
		}
		if(c[i][0]>-1)c[i][0]^=1;
		if(c[i][1]>-1)c[i][1]^=1;
	}
	tid=read();int T=read();
	while(T--)work();
}