//我曾长安走马 十街任斗酒
//惊梦照烽火今宵试新鍪
//倘若魂断沙场 不见失地收
//谁共谁不朽金戈亦染锈
//天命轻狂 应似孤鸿游
//向人世间尽一幅鬼谋
//综艺儿歌 玉怀斟北斗
//河山万里愿与君同守
//我自关山点酒 千秋皆入喉
//更有沸雪酌与风云某
//我是千里故人 青山应白首
//年少犹借银枪逞风流
#include<bits/stdc++.h>
using namespace std;
int n,m,a[255],b[255];
struct sol0{
	int aa[505],ok,bb[505];
	void dfss(int L,int R){
		if(ok)return;
		if(R-L+1==m){
			for(int i=L;i<=R;++i)if(aa[i]!=b[i-L+1])return;
			ok=1;puts("Yes");
			for(int i=n-1;i>=m;--i)printf("%d ",bb[i]);
			printf("\n");return;
		}
		int a1=aa[L]^aa[L+1],a2=aa[R]^aa[R-1];
		swap(aa[R+1],a1),bb[R-L]=1,dfss(L+2,R+1),swap(a1,aa[R+1]);
		swap(aa[L-1],a2),bb[R-L]=2,dfss(L-1,R-2),swap(a2,aa[L-1]);
	}
	void solve(){
		for(int i=n+1;i<=2*n;++i)aa[i]=a[i-n];
		ok=0;dfss(n+1,2*n);
		if(!ok)puts("No");
	}
}db;
int col[1005],sa[1005],p1[1005],p2[1005];
int s1[1005],s2[1005],h1[1005],h2[1005],gs[1005];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int te,T;scanf("%d%d",&te,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		int ya=0,yb=0;
		for(int i=1;i<=n;++i)scanf("%d",&a[i]),ya^=a[i];
		for(int i=1;i<=m;++i)scanf("%d",&b[i]),yb^=b[i];
		if(ya!=yb){
			puts("No");continue;
		}
		if(m==1){
			int yh=0;
			for(int i=1;i<=n;++i)yh^=a[i];
			if(yh!=b[1]){
				puts("No");continue;
			}
			puts("Yes");
			for(int i=1;i<=n-m;++i)printf("%d ",1);
			printf("\n");continue;
		}
		if(te<=2){
			db.solve();
			continue;
		}
		if(m==2){
			int zz=(n%3==0?0:n%3==1?2:1),fl=0;
			for(int R=1;R<=n&&!fl;++R)if(R%3==zz){
				int x=R,yy=0;
				for(int i=1;i<=n;++i)col[i]=2;
				for(int i=0;i<=n;++i){
					if(x%3!=zz&&yy==b[1]){
						puts("Yes");fl=1;
						deque<int>dq;
						for(int j=1;j<=n;++j)dq.emplace_back(col[j]);
						for(int j=1;j<=n-m;++j){
							if(dq[0]==dq[1]){
								printf("1 ");dq.emplace_back(dq[0]);
								dq.pop_front();dq.pop_front();
							}else{
								int r=dq.size();
								assert(dq[r-2]==dq[r-1]);
								printf("2 ");dq.emplace_front(dq[r-1]);
								dq.pop_back();dq.pop_back();
							}
						}
						printf("\n");
						break;
					}
					yy^=a[x],col[x]=1;x=(x+n-2)%n+1;
				}
			}
			if(!fl)puts("No");
			continue;
		}
		for(int i=1;i<=n;++i)sa[i]=sa[i-1]^a[i];
		if(m==3&&b[1]==1&&b[2]==1&&b[3]==1&&a[1]==1&&a[2]==1&&a[3]==1){
			puts("Yes");
			for(int i=1;i<=n-m;++i)printf("%d ",i%2==1?2:1);
			printf("\n");continue;
		}
		if(te<=11){
			int w=0,ff=0,fl=1;
			for(int i=1;i<=m;++i){
				int wz=0;
				for(int j=w+1+ff*3;j<=n;j+=3)if((sa[j]^sa[w])==b[i]){
					if(i==m&&j<n)continue;
					wz=j;break;
				}
				if(!wz){
					fl=0;break;
				}
				for(int j=w+1;j<=wz;++j)col[j]=i;
				ff|=(w-wz>1);w=wz;
			}
			if(!fl){
				puts("No");continue;
			}
			puts("Yes");
			int cnt=0;w=n;
			for(int c=m;c>=1;--c){
				int le=0;
				while(le<w&&col[w-le]==c)++le;
				w-=le;
				if(le==1)break;
				while(le>4){
					printf("2 2 1 ");le-=3;
				}
				printf("2 2 ");++cnt;
			}
			for(int i=1;i<=cnt;++i)printf("1 ");
			printf("\n");continue;
		}
		if(n==2*m){
			int fl=1;
			for(int i=1;i<=m;++i)fl&=((a[2*i-1]^a[2*i])==b[i]);
			if(fl){
				puts("Yes");
				for(int i=1;i<=m;++i)printf("%d ",1);
				printf("\n");continue;
			}
		}
		if(te<=16){
			int A1=0,B1=0;
			for(int i=1;i<=n;++i)if(a[i]==1&&a[i%n+1]==1&&a[(i+1)%n+1]==1){
				A1=i%n+1;break;
			}
			for(int i=1;i<=m;++i)if(b[i]==1&&b[i%m+1]==1&&b[(i+1)%m+1]==1){
				B1=i%m+1;break;
			}
			int ok=0;
			for(int D=0;D<n&&!ok;++D){
				//B1-1~1
				//B1+1~m
				int t1=0,t2=0;col[A1]=B1,gs[B1]=A1;
				for(int i=1;i<=D;++i)p1[++t1]=(A1+i-1)%n+1;
				for(int i=1;i<=n-D-1;++i)p2[++t2]=(A1-i-1+n)%n+1;
				s1[0]=s2[0]=0;h1[0]=h2[0]=0;
				for(int i=1;i<=t1;++i)s1[i]=s1[i-1]^a[p1[i]],h1[i]=h1[i-1]+(p1[i]>A1?1:2);
				for(int i=1;i<=t2;++i)s2[i]=s2[i-1]^a[p2[i]],h2[i]=h2[i-1]+(p2[i]<A1?1:2);
				int w1=0,w2=0,f1=0,f2=0,fl=1;
				for(int i=B1+1;i<=m;++i){
					int B=b[i],wz=0;
					for(int r=w1+1+f1;r<=t1;++r)if((s1[r]^s1[w1])==B){
						if(i==m&&r<t1)continue;
						if((h1[r]-h1[w1])%3!=1)continue;
						wz=r;break;
					}
					if(!wz){
						fl=0;break;
					}
					for(int j=w1+1;j<=wz;++j)col[p1[j]]=i;
					gs[i]=wz-w1;
					f1|=(w1-wz>1);w1=wz;
				}
				for(int i=B1-1;i>=1;--i){
					int B=b[i],wz=0;
					for(int r=w2+1+f2;r<=t2;++r)if((s2[r]^s2[w2])==B){
						if(i==1&&r<t2)continue;
						if((h2[r]-h2[w2])%3!=1)continue;
						wz=r;break;
					}
					if(!wz){
						fl=0;break;
					}
					for(int j=w2+1;j<=wz;++j)col[p2[j]]=i;
					gs[i]=wz-w2;
					f2|=(w2-wz>1);w2=wz;
				}
				if(!fl)continue;
				ok=1;puts("Yes");
				/*
				deque<int>dq;
				for(int i=1;i<=n;++i)dq.emplace_back(col[i]);
				vector<int>V(n+1);
				if(t2&&p2[t2]>A1){
					for(int i=1;i<=A1-1;++i){
						int c=col[i];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(u>=2){
								dq.pop_front();dq.pop_front();dq.emplace_back(c);
								printf("1 ");continue;
							}
							if(u==0&&v==2)break;
							dq.pop_back();dq.pop_back();dq.emplace_front(c);
							printf("2 ");
						}
					}
					for(int i=1;i<=t2;++i){
						int c=col[p2[i]];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(u>=2){
								dq.pop_front();dq.pop_front();dq.emplace_back(c);
								printf("1 ");continue;
							}
							dq.pop_back();dq.pop_back();dq.emplace_front(c);
							printf("2 ");
						}
					}
					for(int i=p1[t1];t1&&i>=A1+1;--i){
						int c=col[i];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(v>=2){
								dq.pop_back();dq.pop_back();dq.emplace_front(c);
								printf("2 ");
							}
							if(u==2&&v==0)break;
							dq.pop_front();dq.pop_front();dq.emplace_back(c);
							printf("1 ");continue;
						}
					}
					for(int i=1;i<=t1;++i){
						int c=col[p1[i]];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(v>=2){
								dq.pop_back();dq.pop_back();dq.emplace_front(c);
								printf("2 ");
							}
							dq.pop_front();dq.pop_front();dq.emplace_back(c);
							printf("1 ");continue;
						}
					}
				}else{
					for(int i=n;i>=A1+1;--i){
						int c=col[i];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(v>=2){
								dq.pop_back();dq.pop_back();dq.emplace_front(c);
								printf("2 ");
							}
							if(u==2&&v==0)break;
							dq.pop_front();dq.pop_front();dq.emplace_back(c);
							printf("1 ");continue;
						}
					}
					for(int i=1;i<=t1;++i){
						int c=col[p1[i]];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(v>=2){
								dq.pop_back();dq.pop_back();dq.emplace_front(c);
								printf("2 ");
							}
							dq.pop_front();dq.pop_front();dq.emplace_back(c);
							printf("1 ");continue;
						}
					}
					for(int i=p2[t2];t2&&i<=A1-1;++i){
						int c=col[i];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(u>=2){
								dq.pop_front();dq.pop_front();dq.emplace_back(c);
								printf("1 ");continue;
							}
							if(u==0&&v==2)break;
							dq.pop_back();dq.pop_back();dq.emplace_front(c);
							printf("2 ");
						}
					}
					for(int i=1;i<=t2;++i){
						int c=col[p2[i]];
						while(1){
							int k=dq.size(),u=0,v=0;
							while(dq[u]==c)++u;
							while(dq[k-v-1]==c)++v;
							if(u+v<=1)break;
							if(u>=2){
								dq.pop_front();dq.pop_front();dq.emplace_back(c);
								printf("1 ");continue;
							}
							dq.pop_back();dq.pop_back();dq.emplace_front(c);
							printf("2 ");
						}
					}
				}
				*/
				for(int i=1;i<=n-m;++i)printf("%d ",1);
				printf("\n");break;
			}
			if(!ok)puts("No");
			continue;
		}
		int ok=0;
		for(int A1=1;A1<=n;++A1)for(int B1=1;B1<=m;++B1)if(a[A1]==b[B1]){
			if(ok)continue;
			for(int D=0;D<n&&!ok;++D){
				//B1-1~1
				//B1+1~m
				int t1=0,t2=0;col[A1]=B1,gs[B1]=A1;
				for(int i=1;i<=D;++i)p1[++t1]=(A1+i-1)%n+1;
				for(int i=1;i<=n-D-1;++i)p2[++t2]=(A1-i-1+n)%n+1;
				s1[0]=s2[0]=0;h1[0]=h2[0]=0;
				for(int i=1;i<=t1;++i)s1[i]=s1[i-1]^a[p1[i]],h1[i]=h1[i-1]+(p1[i]>A1?1:2);
				for(int i=1;i<=t2;++i)s2[i]=s2[i-1]^a[p2[i]],h2[i]=h2[i-1]+(p2[i]<A1?1:2);
				int w1=0,w2=0,f1=0,f2=0,fl=1;
				for(int i=B1+1;i<=m;++i){
					int B=b[i],wz=0;
					for(int r=w1+1+f1;r<=t1;++r)if((s1[r]^s1[w1])==B){
						if(i==m&&r<t1)continue;
						if((h1[r]-h1[w1])%3!=1)continue;
						wz=r;break;
					}
					if(!wz){
						fl=0;break;
					}
					for(int j=w1+1;j<=wz;++j)col[p1[j]]=i;
					gs[i]=wz-w1;
					f1|=(w1-wz>1);w1=wz;
				}
				for(int i=B1-1;i>=1;--i){
					int B=b[i],wz=0;
					for(int r=w2+1+f2;r<=t2;++r)if((s2[r]^s2[w2])==B){
						if(i==1&&r<t2)continue;
						if((h2[r]-h2[w2])%3!=1)continue;
						wz=r;break;
					}
					if(!wz){
						fl=0;break;
					}
					for(int j=w2+1;j<=wz;++j)col[p2[j]]=i;
					gs[i]=wz-w2;
					f2|=(w2-wz>1);w2=wz;
				}
				if(!fl)continue;
				ok=1;puts("Yes");
				for(int i=1;i<=n-m;++i)printf("%d ",1);
				printf("\n");break;
			}
	}
		if(!ok)puts("No");
	}
	return 0;
}
