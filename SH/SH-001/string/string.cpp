#include <bits/stdc++.h>
int C,T,N,K,as[100009];
char s[209];
inline int id(int a,int b,int c,int d) {
	int ans=a;
	ans=ans*2+b;
	ans=ans*3001+c;
	ans=ans*280+d;
	return ans;
}
int ti,a,b,c,d,zt[202][2],zt2[202][2],zt3[202][2],sq[202];
inline void gx(int st) {
	d=st%280;
	st/=280;
	c=st%3001;
	st/=3001;
	b=st%2;
	st/=2;
	a=st;
}
std::bitset<201*2*3001*281> vq,vq2;
int dp[201*2*3001*281];
std::queue<int> q;
signed main(void) {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d %d",&C,&T);
	while(T--) {
		scanf("%d %d",&N,&K);
		scanf("%s",s+1);
		vq=vq2;
		vq[id(0,0,0,0)]=1;
		q.push(id(0,0,0,0));
		memset(zt,0,sizeof(zt));
		memset(zt2,0,sizeof(zt2));
		memset(zt3,0,sizeof(zt3));
		for(int i=0;i<=N;i++) {
			for(int j=0;j<2;j++) {
				for(int k=1;k<=i;k++) sq[k]=s[k]-'0';
				sq[i+1]=j;
				int as=0;
				for(int l=1;l<=i+1;l++) {
					for(int a=1;a<=N+1;a++) {
						int v1=sq[l+a-1],v2=s[a]-'0';
						if(l+a-1>i+1) v1=-1;
						if(a>N) v2=-1;
						if(v1==-1) {
							as=i+2-l;
							break;
						}
						if(v1!=v2) {
							break;
						}
					}
					if(as) break;
				}
				zt[i][j]=as;
				for(int l=1;l<=i+1;l++) {
					int gg=0;
					for(int a=1;a<=N+1;a++) {
						int v1=sq[l+a-1],v2=s[a]-'0';
						if(l+a-1>i+1) v1=-1;
						if(a>N) v2=-1;
						if(v1!=v2) {
							if(v1<v2) {
								if(l<=i+1-as) zt2[i][j]++;
								zt3[i][j]++;
							}
							break;
						}
						if(v1==-1&&v2==-1) break;
					}
				}
			}
		}
	//	printf("%d\n",zt3[0][1]);
		int zx=-1;
		while(!q.empty()) {
			int cur=q.front();q.pop();
			gx(cur);
			//a,b,c,d
			if(b==1&&c==K) {
				zx=cur;
				break;
			}
			for(int j=0;j<2;j++) {
				int na=zt[a][j],nb=b,nc=c+zt3[a][j]+d,nd=d+zt2[a][j];
				if(na==N) nb=1;
				if(nc>K) continue;
//				printf("%d %d %d %d %d %d %d %d\n",a,b,c,d,na,nb,nc,nd);
//				assert(nd<=280);
				int ee=id(na,nb,nc,nd);
//				printf("?? %d\n",ee);
				if(vq[ee]==0) {
					vq[ee]=1;
					dp[ee]=2*cur+j;
					q.push(ee);
				}
			}
		}
		while(!q.empty()) q.pop();
		if(zx<0) {
			printf("Impossible\n");
			continue;
		}
//		printf("%d\n",vq.count());
		int cc=0;
		while(zx) {
			as[++cc]=dp[zx]%2;
			zx=dp[zx]/2;
		}
		for(int i=cc;i>=1;i--) printf("%d",as[i]);
		printf("\n");
	}
}