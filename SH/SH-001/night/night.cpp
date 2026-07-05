#include <bits/stdc++.h>
int C,T,N,M,a[255],b[255],c[2009],ok1[255][255],ok2[255][255],as[255],la[255][4][255][2][2],ll[255],rr[255],
cl[255],vv[255],tq[100],nxt[255];
bool dp[4][255][2][2];
inline void mk1(int cc,int a,int b) {
	int ct=0;
	while(1) {
		if(a>=2&&ok1[a-2][b+1]) {
			a-=2;b++;
			as[++ct]=1;
		} else if(b>=2&&ok1[a+1][b-2]) {
			b-=2;a++;
			as[++ct]=2;
		} else break;
	}
	assert(ct==cc);
}
inline void mk2(int cc,int a,int b) {
	int ct=0;
	while(1) {
		if(a>=2&&ok2[a-2][b+1]) {
			a-=2;b++;
			as[++ct]=1;
		} else if(b>=2&&ok2[a+1][b-2]) {
			b-=2;a++;
			as[++ct]=2;
		} else break;
	}
	assert(ct==cc);
}
int fd[3][255][255],ss[255];
bool chk() {
	for(int i=1;i<=N;i++) vv[i]=a[i]^vv[i-1];
	for(int i=1;i<=N-M;i++) as[i]=1;
	for(int i=1;i<=N;i++) {
		nxt[i]=N+1;
		for(int j=i+3;j<=N;j+=3) {
			if(vv[j]==vv[i]) {
				nxt[i]=j;
				break;
			}
		}
	}
	for(int i=1;i<3;i++) {
		for(int j=1;j<=M;j++) {
			for(int k=0;k<=N;k++) {
				fd[i][j][k]=N+1;
				int sq=(vv[k]^b[j]);
				for(int l=k+i;l<=N;l+=3) {
					if(vv[l]==sq) {
						fd[i][j][k]=l;
						break;
					}
				}
			}
		}
	}
	int uu=0;
	for(int i=1;i<=M;i++) {
		//i kaishi
		//1 ~ i-1 *2
		for(int j=i-1;j<=i;j++) {
			memset(dp,0,sizeof(dp));
			int s1=0,s2=0;
			for(int i=0;i<=3;i++) {
				ss[i]=tq[i]%3;
			}
			if(j==i-1) {
				for(int i=1;i<=N+1;i++) dp[cl[i-1]][i-1][1][1]=1;
				s2=1;
			} else {
				for(int i=1;i<=N+1;i++) dp[cl[i-1]][i-1][0][0]=1;				
			}
			for(int l=2;l<=M;l++) {
				int id=(i+l-2)%M+1;
				int va=b[(i+l-2)%M+1];
				int f1=0;
				if(id<=i-1) {
					f1=2;
				} else {
					f1=3;
				}
				int tx=l,mb=1;
				if(f1==2) mb=2;
				for(int j=0;j<=3;j++) {
					for(int k=N+tx-M;k>=l-2;k--) {
						for(int aa=s1;aa<2;aa++) {
							for(int b=s2;b<2;b++) {
//								uu++;
								if(dp[j][k][aa][b]==0) continue;
								for(int l=fd[mb][id][k];l<=N;l=nxt[l]) {
									int le=l-k;
									int na=0,nb=b;
									if(le==1) na=1;
									if(aa==0&&(le==1)) nb++;
									if(nb<=1) {
//										assert(l%3==(ss[j]+mb)%3);
										dp[j][l][na][nb]=1;
										la[tx][j][l][na][nb]=k*4+2*aa+b;
									}
								}
								dp[j][k][aa][b]=0;
							}
						}
					}
 				}
				for(int j=0;j<=3;j++) ss[j]=(ss[j]+mb)%3;
			}
			for(int l=0;l<=3;l++) {
				for(int r=0;r<=N;r++) {
					int oo=0,xx=0,yy=0;
					for(int a=0;a<2;a++) for(int b=0;b<2;b++) {
						if(dp[l][r][a][b]) oo=1,xx=a,yy=b;
					}
					if(oo) {
						int ff=0;
						if(j>=i) ff=1;
						int uuu=0;
						if(ff&&ok1[tq[l]][N-r]) {
							uuu=1;
						}
						if((ff==0)&&ok2[tq[l]][N-r]) {
							uuu=1;
						}
						if(uuu==0) continue;
						int cur=r;
						//printf("?? %d %d %d %d %d\n",l,cur,xx,yy);
						for(int s=M;s>=2;s--) {
							rr[s]=cur;
							ll[s]=la[s][l][cur][xx][yy]/4+1;
					//		printf("%d %d %d %d %d\n",s,ll[s],rr[s],l,r);
							int ss=la[s][l][cur][xx][yy];
							cur=ss/4;
							xx=(ss%4)/2;
							yy=(ss%2);
						}
						l=cur+1;
//						assert(cur==l-1);
						int rt=M-i+1,cc=N-M,ct=0;
						for(int i=rt;i>=2;i--) {
							if((rr[i]-ll[i]+1)>1) {
								as[cc--]=1;
								ct++;
							} else break;
						}
						for(int i=1;i<=ct;i++) {
							as[cc--]=2;
							as[cc--]=2;
							int id=rt-ct+i,le=rr[id]-ll[id]+1;
							assert(le>=4&&(le%3==1));							
							for(int j=7;j<=rr[id]-ll[id]+1;j+=3) {
								as[cc--]=1;
								as[cc--]=2;
								as[cc--]=2;
							}
						}
						for(int j=1;j<i;j++) {
							int le=rr[rt+j]-ll[rt+j]+1;
							assert(le%3==2);
							as[cc--]=2;
							for(int j=5;j<=le;j+=3) {
								as[cc--]=1;
								as[cc--]=2;
								as[cc--]=2;																
							}
						}
					//	printf("%d %d %d\n",ff,l,r);
					//	for(int i=2;i<=M;i++) printf("%d %d\n",ll[i],rr[i]);
						if(ff) {
							as[cc--]=2;
							int ct2=0;
							if(ct!=rt-1) {
								for(int j=2;j<=rt;j++) {
									if(rr[j]-ll[j]+1>1) {
										as[cc--]=2;
										ct2++;
									} else break;
								}
							}
							for(int i=1;i<=ct2;i++) {
								as[cc--]=1;
								as[cc--]=1;
								int id=ct2-i+2,le=rr[id]-ll[id]+1;
								assert(le>=4&&(le%3==1));							
								for(int j=7;j<=rr[id]-ll[id]+1;j+=3) {
									as[cc--]=2;
									as[cc--]=1;
									as[cc--]=1;
								}
							}
							mk1(cc,l-1,N-r);
						} else {
							mk2(cc,l-1,N-r);
						}

						return 1;
					}
				}
			}
		}
	}
	return 0;
}
void rs1(int a,int b) {
	if(ok1[a][b]||(a+b)>250) return;
	ok1[a][b]=1;
	if(a>=1) rs1(a-1,b+2);
	if(b>=1) rs1(a+2,b-1);
}
void rs2(int a,int b) {
	if(ok2[a][b]||(a+b)>250) return;
	ok2[a][b]=1;
	if(a>=1) rs2(a-1,b+2);
	if(b>=1) rs2(a+2,b-1);
}
signed main(void) {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d %d",&C,&T);
	rs1(0,2);
	rs2(1,0);
	cl[0]=0;
	cl[1]=1;
	cl[2]=2;
	cl[3]=0;
	cl[4]=3;
	tq[0]=0;
	tq[1]=1;
	tq[2]=2;
	tq[3]=4;
	for(int i=5;i<=250;i++) cl[i]=cl[i-3];
	for(int i=0;i<=125;i++) {
		for(int j=0;j<=125;j++) {
			int xx=tq[cl[i]];
			assert((ok1[i][j]==ok1[xx][j])&&(ok2[i][j]==ok2[xx][j]));
		}
	}
	//printf("%d\n",ok2[2][1]);
	while(T--) {
		scanf("%d %d",&N,&M);
		int s1=0,s2=0;
		for(int i=1;i<=N;i++) {
			scanf("%d",&a[i]);
			s1^=a[i];
		}
		for(int i=1;i<=M;i++) {
			scanf("%d",&b[i]);
			s2^=b[i];
		}
		if(s1!=s2) {
			printf("No\n");
			continue;
		}
		if(0) {
			bool fd=0;
			for(int i=0;i<(1<<N-M);i++) {
				int l=N,r=2*N-1;
				for(int j=l;j<=r;j++) c[j]=a[j-l+1];
				for(int j=1;j<=N-M;j++) {
					if((i>>j-1)&1) {
						c[l-1]=c[r]^c[r-1];
						r-=2;
						l--;
					} else {
						c[r+1]=c[l]^c[l+1];
						l+=2;
						r++;
					}
				}
				bool gg=0;
				for(int j=l;j<=r;j++) {
					if(c[j]!=b[j-l+1]) {
						gg=1;
						break;
					}
				}		
				if(gg) {
					continue;
				}		
				fd=1;
				printf("Yes\n");
				for(int j=1;j<=N-M;j++) {
					if((i>>j-1)&1) {
						printf("2 ");
					} else {
						printf("1 ");						
					}
				}
				printf("\n");
				break;
			}
			if(fd==0) {
				printf("No\n");
			}
			continue;
		} else if(M==1) {
			printf("Yes\n");
			for(int i=1;i<=N-M;i++) {
				printf("1 ");
			}
			printf("\n");			
		} else {
			if(chk()) {
				printf("Yes\n");
				for(int i=1;i<=N-M;i++) {
					printf("%d ",as[i]);
				}
				printf("\n");
				continue;
			}
			std::reverse(a+1,a+N+1);
			std::reverse(b+1,b+M+1);
			if(chk()) {
				printf("Yes\n");
				for(int i=1;i<=N-M;i++) {
					printf("%d ",3-as[i]);
				}
				printf("\n");
				continue;
			}
			printf("No\n");
		}
	}
}
