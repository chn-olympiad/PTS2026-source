#include<bits/stdc++.h>
using namespace std;
int cs,T,n,m,a[259],b[259],shu;
deque<int> q;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d %d",&cs,&T);
	while(T--){
		scanf("%d %d",&n,&m);
		for(int i=1;i<=n;i++)scanf("%d",a+i);
		for(int i=1;i<=m;i++)scanf("%d",b+i);
		if(n==m){
			shu=1;
			for(int i=1;i<=n;i++)if(a[i]!=b[i])shu=0;
			if(shu)puts("Yes"),puts("");
			else puts("No");
			continue;
		}
		if(cs<=2){
			shu=0;
			for(int s=0;s<(1<<n-m);s++){
				while(q.size())q.pop_back();
				for(int i=1;i<=n;i++)q.push_back(a[i]);
				int x=s,id=0;
				while(id<n-m){
					if(x&1){
						int A=q.back();q.pop_back();
						int B=q.back();q.pop_back();
						q.push_front(A^B);
					}
					else {
						int A=q.front();q.pop_front();
						int B=q.front();q.pop_front();
						q.push_back(A^B);
					}
					x>>=1,id++;
				}
				bool ok=1;
				for(int i=1;i<=m;i++)
					if(q.front()!=b[i]){ok=0;break;}
					else q.pop_front();
				if(ok){
					shu=1;
					puts("Yes");
					x=s,id=0;
					while(id<n-m){
						if(x&1)printf("2 ");
						else printf("1 ");
						x>>=1,id++;
					}
					break;
				}
			}
			if(!shu)puts("No");
			else puts("");
		}
		else if(cs==3){
			shu=0;
			for(int i=1;i<=n;i++)shu^=a[i];
			if(shu==b[1]){
				puts("Yes");
				for(int i=1;i<n;i++)printf("1 ");
				puts("");
			}
			else puts("No");
		}
	}
}