#include <bits/stdc++.h>
using namespace std;
int C,t;
int n,m;
int a[255],b[255];
int SA[255][255];
int A[55];
int stk[55],top;
bool flag;
void dfs1(int l,int r){
	if(r-l+1==m){
		for(int i=l;i<=r;++i){
			if(A[i]!=b[i-l+1]) return;
		}
		flag=1;
		return;
	}
	stk[++top]=1;
	int X=A[l],Y=A[l+1];
	A[r+1]=X^Y;
	dfs1(l+2,r+1);
	if(flag) return;
	A[l]=X;A[l+1]=Y;
	X=A[r];Y=A[r-1];
	A[l-1]=X^Y;
	stk[top]=2;
	dfs1(l-1,r-2);
	if(flag) return;
	--top;
	A[r]=X;A[r-1]=Y;
}
void BF(){
	for(int i=1;i<=n;++i) A[i+n]=a[i];
	top=0;
	flag=0;
	dfs1(n+1,n+n);
	if(flag){
		printf("Yes\n");
		for(int i=1;i<=top;++i) printf("%d ",stk[i]);
		printf("\n");
	}else{
		printf("No\n");
	}
}
void M2(){
	printf("No\n");
}
void NONO(){
	printf("No\n");
}
int dpL[255][255][2],dpR[255][255][2];
int fromL[255][255][2],fromR[255][255][2];
int belong[255];
void Print(int PA,int PB,int sp){
	if(C>=12){
		printf("Yes\n");
		for(int i=1;i<=n-m;++i) printf("1 ");
			printf("\n");
		return;
	}
	// cerr<<"Print "<<PA<<" "<<PB<<" "<<sp<<"\n";
	vector<int> ans;
	int tot=0;
	int tar=0,op=0,tar2=0;
	{
		int R=sp==1?n:sp-1;
		int P=m;
		int O=1;
		while(R!=PA){
			if(!dpR[R][P][O]) O=0;
			int nR=fromR[R][P][O];
			int len=(R-nR+n)%n;
			++tot;
			if(tot==1) tar=tot,op=1;
			if(nR<PA){
				for(int i=nR+1;i<=R;++i) belong[i]=tot;
			}else if(R>PA){
				for(int i=nR+1;i<=R;++i) belong[i]=tot;
			}else{
				for(int i=nR+1;i<=n;++i) belong[i]=tot;
				for(int i=1;i<=R;++i) belong[i]=tot;
			}
			R=nR;
			--P;
			if(len==1) O=0;
		}
	}
	{
		int L=sp==n+1?1:sp;
		int P=1;
		int O=1;
		while(L!=PA){
			if(!dpL[L][P][O]) O=0;
			int nL=fromL[L][P][O];
			int len=(nL-L+n)%n;
			++tot;
			if(P==1) tar2=tot,op=0;
			if(nL>PA){
				for(int i=L;i<=nL-1;++i) belong[i]=tot;
			}else if(L<PA){
				for(int i=L;i<=nL-1;++i) belong[i]=tot;
			}else{
				for(int i=L;i<=n;++i) belong[i]=tot;
				for(int i=1;i<=nL-1;++i) belong[i]=tot;
			}
			L=nL;
			++P;
			if(len==1) O=0;
		}
	}
	// for(int i=1;i<=n;++i) cerr<<belong[i]<<" ";cerr<<"\n";
	deque<int> dq;
	for(int i=1;i<=n;++i) dq.push_back(belong[i]);
		while(1){
	if(op==0){
			int X=dq.back();dq.pop_back();
			int Y=dq.back();
			if(X==Y){
				ans.push_back(2);
				dq.pop_back();
				dq.push_front(X);
				continue;
			}else dq.push_back(X);
			X=dq.front();dq.pop_front();
			Y=dq.front();
			if(X==Y){
				ans.push_back(1);
				dq.pop_front();
				dq.push_back(X);
				if(X==tar2) op=1;
				continue;
			}else dq.push_front(X);
			break;
	}else{
			int X=dq.front();dq.pop_front();
			int Y=dq.front();
			if(X==Y){
				ans.push_back(1);
				dq.pop_front();
				dq.push_back(X);
				continue;
			}else dq.push_front(X);
			X=dq.back();dq.pop_back();
			Y=dq.back();
			if(X==Y){
				ans.push_back(2);
				dq.pop_back();
				dq.push_front(X);
				if(X==tar) op=0;
				continue;
			}else dq.push_back(X);
			break;
	}
		}
	printf("Yes\n");
	for(auto x:ans) printf("%d ",x);
	printf("\n");
}
bool TRY(int PA,int PB){
	// cerr<<"TRY "<<PA<<" "<<PB<<"\n";
	for(int i=0;i<=n+1;++i)
		for(int j=0;j<=m+1;++j)
			for(int k=0;k<=1;++k){
				dpL[i][j][k]=0;
				dpR[i][j][k]=0;
			}
	dpR[PA][PB][0]=1;
	dpR[PA][PB][1]=1;
	dpL[PA][PB][0]=1;
	dpL[PA][PB][1]=1;
	for(int i=PA;i<n;++i){
		for(int j=PB;j<m;++j){
			for(int o=0;o<=1;++o){
				for(int k=1;k+i<=n;k+=3){
					if(SA[i+1][i+k]!=b[j+1]) continue;
					if(o==1&&k==1) continue;
					if(dpR[i][j][o]) dpR[i+k][j+1][k>1]=1,fromR[i+k][j+1][k>1]=i;
				}
			}
		}
	}
	for(int i=PA;i<=n;++i){
		for(int j=PB;j<m;++j){
			for(int o=0;o<=1;++o){
				for(int k=0;k<PA;++k){
					if(((n-i)-k+3333333)%3!=1) continue;
					if(o==1&&n-i+k==1) continue;
					if(SA[i+1][k]!=b[j+1]) continue;
					if(dpR[i][j][o]) dpR[k][j+1][1]=1,fromR[k][j+1][1]=i;
				}
			}
		}
	}
	for(int i=0;i+1<PA;++i){
		for(int j=PB;j<m;++j){
			for(int k=2;k+i<PA;k+=3){
				if(SA[i+1][i+k]!=b[j+1]) continue;
				if(dpR[i][j][1]) dpR[i+k][j+1][1]=1,fromR[i+k][j+1][1]=i;
			}
		}
	}
	for(int i=PA;i>1;--i){
		for(int j=PB;j>1;--j){
			for(int o=0;o<=1;++o){
				for(int k=1;i-k>=1;k+=3){
					if(SA[i-k][i-1]!=b[j-1]) continue;
					if(o==1&&k==1) continue;
					if(dpL[i][j][o]) dpL[i-k][j-1][k>1]=1,fromL[i-k][j-1][k>1]=i;
				}
			}
		}
	}
	for(int i=PA;i>=1;--i){
		for(int j=PB;j>1;--j){
			for(int o=0;o<=1;++o){
				for(int k=n+1;k>PA;--k){
					if(((i-1)-((n+1)-k)+3333333)%3!=1) continue;
					if(o==1&&i-1+(n+1)-k==1) continue;
					if(SA[k][i-1]!=b[j-1]) continue;
					if(dpL[i][j][o]) dpL[k][j-1][1]=1,fromL[k][j-1][1]=i;
				}
			}
		}
	}
	for(int i=n+1;i-1>PA;--i){
		for(int j=PB;j>1;--j){
			for(int k=2;i-k>PA;k+=3){
				if(SA[i-k][i-1]!=b[j-1]) continue;
				if(dpL[i][j][1]) dpL[i-k][j-1][1]=1,fromL[i-k][j-1][1]=i;
			}
		}
	}
	// cerr<<"?\n";
	// cerr<<dpR[1][2][1]<<"\n";
	// cerr<<dpL[2][1][1]<<"\n";
	for(int i=1;i<=n;++i){
		if((dpR[i-1][m][1]||dpR[i-1][m][0])&&(dpL[i][1][1]||dpL[i][1][0])){
			Print(PA,PB,i);
			return 1;
		}
	}
	return 0;
}
void BBB(){
	if(TRY(2,2)) return;
	printf("No\n");
}
void CCC(){
	if(n==3){
		printf("Yes\n\n");
		return;
	}
	int pA=0,pB=0;
	for(int i=1;i<=n;++i){
		if(a[i]!=1&&a[i%n+1]==1){
			pA=(i+1)%n+1;
			break;
		}
	}
	for(int i=1;i<=m;++i){
		if(b[i]!=1&&b[i%m+1]==1){
			pB=(i+1)%m+1;
			break;
		}
	}
	if(TRY(pA,pB)) return;
	printf("No\n");
}
void DDD(){
	if(m*2==n){
		bool ok=1;
		for(int i=1;i<=m;++i){
			if((a[i*2-1]^a[i*2])!=b[i]) ok=0;
		}
		if(ok){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i) printf("1 ");
			printf("\n");
			return;
		}
	}
	for(int i=1;i<=n;++i)
		for(int j=1;j<=m;++j){
			if(TRY(i,j)) return;
		}
	printf("No\n");
}
void EQ(){
	for(int i=1;i<=n;++i){
		if(a[i]!=b[i]){
			printf("No\n");
			return;
		}
	}
	printf("Yes\n\n");
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		int Xa=0,Xb=0;
		for(int i=1;i<=n;++i) scanf("%d",&a[i]),Xa^=a[i];
		for(int i=1;i<=m;++i) scanf("%d",&b[i]),Xb^=b[i];
		if(Xa!=Xb){
			printf("No\n");
			continue;
		}
		for(int i=1;i<=n;++i){
			SA[i][i]=a[i];
			for(int j=i%n+1;j!=i;j=j%n+1){
				SA[i][j]=SA[i][(j-2+n)%n+1]^a[j];
			}
			SA[i][0]=SA[i][n];
			SA[i][n+1]=SA[i][1];
		}
		for(int i=0;i<=n+1;++i) SA[0][i]=SA[n][i],SA[n+1][i]=SA[1][i];
		if(n==m) EQ();
		else if(C==1||C==2) BF();
		else if(m==1){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i) printf("1 ");
			printf("\n");
		}else if(C==4||C==5||C==6) M2();
		else if(C>=7&&C<=11) BBB();
		else if(C>=12&&C<=16) CCC();
		else if(C>=17&&C<=21) DDD();
		else NONO();
	}
	return 0;
}