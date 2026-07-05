#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,fg=0;
int a[260],b[260],sa[35],sb[35],s[260];
deque<int>dq;
void dfs(int now){
//	printf("%d\n",now);
//	for(auto i:dq)
//		printf("%d ",i);
//	printf(" @@@\n");
	if(fg)return;
	if(now==1)return;
	if(now==m){
		int cnt=0;
		for(auto i:dq){
//			printf("%d ",i);
			if(i!=b[++cnt])return;
		}

		printf("Yes\n");
		for(int i=1;i<=n-m;i++)
			printf("%d ",s[i]);
		fg=1;
		return;
	}
	int f1=0,f2=0,b1=0,b2=0;
	f1=dq.front();dq.pop_front();
	f2=dq.front();dq.push_front(f1);
	b1=dq.back();dq.pop_back();
	b2=dq.back();dq.push_back(b1);
	if(dq.size()==2){
		dq.push_front(f1^f2);
		dfs(now-1);
//		printf("?");
		return;
	}
	dq.pop_front();dq.pop_front();
	dq.push_back(f1^f2);
	s[n-now+1]=1;
	dfs(now-1);
	if(fg)return;
	s[n-now+1]=0;
	dq.pop_back();
	dq.push_front(f2);dq.push_front(f1);
	
	dq.pop_back();dq.pop_back();
	dq.push_front(b1^b2);
	s[n-now+1]=2;
	dfs(now-1);
	if(fg)return;
	s[n-now+1]=0;
	dq.pop_front();
	dq.push_back(b2);dq.push_back(b1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		memset(sa,0,sizeof(sa));
		memset(sb,0,sizeof(sb));
		memset(s,0,sizeof(s));
		scanf("%d%d",&n,&m);
		fg=0;
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			int x=a[i];
			for(int j=29;j>=0;j--){
				if(x>=(1<<j))
					x-=(1<<j),sa[j]++;
			}
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
			int x=b[i];
			for(int j=29;j>=0;j--){
				if(x>=(1<<j))
					x-=(1<<j),sb[j]++;
			}
		}
		int flag=0,sum=0;
		for(int i=0;i<=29;i++){
//			printf("    %d %d %d\n",i,sa[i],sb[i]);
			if(sa[i]%2!=sb[i]%2){
				flag=1;
				break;
			}
			if(sa[i]==0&&sb[i]){
				flag=1;
				break;
			}
			sum+=abs(sa[i]-sb[i]);
		}
		if(flag)printf("No\n");
		else{
//			if(n%3)printf("not even wrong\n");
//			else printf("?\n");
			while(!dq.empty())dq.pop_front();
			for(int i=1;i<=n;i++)
				dq.push_back(a[i]);
			dfs(n);
			if(!fg)printf("No");
			printf("\n");
		}
	}
	return 0;
}
