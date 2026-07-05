#include<bits/stdc++.h>
using namespace std;

int Tid,T,n,m;
int a[310],b[310];
int sum[310];

int XOR(int l,int r){
	if(l>n) l-=n;
	if(r>n) r-=n;
	if(l<=r) return sum[r]^sum[l-1];
	return sum[r]^sum[l-1]^sum[n];
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	scanf("%d%d",&Tid,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;++i) scanf("%d",&a[i]);
		for(int i=1;i<=m;++i) scanf("%d",&b[i]);
		for(int i=1;i<=n;++i) sum[i]=sum[i-1]^a[i];

		int Tag=0;
		if(n<=16){
			for(int S=0;S<(1<<(n-m));++S){
				deque<int> q;
				for(int i=1;i<=n;++i) q.push_back(a[i]);
				for(int i=1;i<=n-m;++i){
					if(S>>(i-1)&1){
						int A=q.back();q.pop_back();
						int B=q.back();q.pop_back();
						q.push_front(A^B);
					}
					else{
						int A=q.front();q.pop_front();
						int B=q.front();q.pop_front();
						q.push_back(A^B);
					}
				}
				int tag=1;
				for(int i=1;i<=m;++i){
					if(q.front()!=b[i]) tag=0;
					q.pop_front();
				}
				if(tag){
					printf("Yes\n");
					Tag=1;
					for(int i=1;i<=n-m;++i){
						if(S>>(i-1)&1) printf("2 ");
						else printf("1 ");
					}
					printf("\n");
					break;
				}
			}
			if(!Tag) printf("No\n");
			continue;
		}
		if(m==1){
			if(b[1]==XOR(1,n)){
				printf("Yes\n");
				for(int i=1;i<=n-m;++i) printf("1 ");
			}
			else printf("No\n");
			continue;
		}
		if(m==2&&n%3==0){
			for(int i=1;i<=n;++i){
				if(i%3==0) continue;
				if(i%3==1){
					for(int j=3;j<=n;j+=3){
						if(XOR(j,j+i-1)==b[1]&&XOR(j+i,j-1)==b[2]){
							printf("Yes\n");
							for(int k=1;k<=n-m;++k) printf("1 ");
							printf("\n");
							Tag=1;
							break;
						}
					}
				}
				else{
					for(int j=2;j<=n;j+=3){
						if(XOR(j,j+i-1)==b[1]&&XOR(j+i,j-1)==b[2]){
							printf("Yes\n");
							for(int k=1;k<=n-m;++k) printf("1 ");
							printf("\n");
							Tag=1;
							break;
						}
					}
				}
				if(Tag) break;
			}
			if(!Tag) printf("No\n");
			continue;
		}
		
		int Sum=0;
		for(int i=1;i<=m;++i) Sum^=b[i];
		if(Sum!=sum[n]) printf("No\n");
		else{
			printf("Yes\n");
			for(int i=1;i<=n-m;++i) printf("1 ");
			printf("\n");
		}
	}

	return 0;
}