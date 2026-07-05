#include<bits/stdc++.h>
using namespace std;
int cun[105],ans[105],zans=0;;
int n,k;
string s;
int ll[3005],shu[3005];
void solve1(){
	long long chu=(n+2)*(n-1)/2;
	if(k<chu){
		printf("Impossible\n");
		return ;
	}
	if(k==chu){
		for(int i=1;i<=n;i++){
			cout<<s[i];
		}
		printf("\n");
		return ;
	}
	long long zong=chu;
//	printf("%d\n",zong);
	int cnt=0;
	ll[++cnt]=n;
	long long maxx=(k-zong)/(n-1);
	int minn=0x3f3f3f3f;
	for(int i=0;i<=maxx;i++){
		memset(ll,0,sizeof(ll));
		int ge=n+i;
		chu=zong+i*(n-1);
		ll[1]=n+i;
		cnt=2;
		long long now=0;
		while(chu<k){
			if(now>=n-1){
				if(chu+n-1<=k){
					chu=chu+n-1;
					ll[cnt]++;
					ge++;
				}
				else{
					cnt++;
					now=0;
				}
			}
			else{
				now++;
				if(chu+now<=k){
					chu=chu+now;
					ll[cnt]++;
					ge++;
				}
				else{
					cnt++;
					now=0;
				}
			}
		}
		if(ll[cnt]==0){
			cnt--;
		}
		ge=ge+cnt-1;
//		printf("%d %d\n",i,ge);
		if(ge<minn){
			minn=ge;
			for(int i=1;i<=cnt;i++){
				ans[i]=ll[i];
			}
			zans=cnt;
		}
	} 
	for(int i=1;i<=ans[1];i++){
		printf("0");
	}
	for(int i=2;i<=zans;i++){
		printf("1");
		for(int j=1;j<=ans[i];j++){
			printf("0");
		}
	}
	printf("\n");
}
bool flagg=0;
void dfs(int x,int l,int r,int zong){
//	printf("1");
	if(flagg){
		return ;
	}
	if(x>zong){
		int cnt=0;
		for(int i=1;i<=zong;i++){
			bool duan=0;
			for(int j=i;j<=zong;j++){
				int l=j-i+1;
				if(l<=n){
					int pos=s[l]-'0';
//					printf("%d %d\n",j,pos);
					if(cun[j]<pos){
						cnt++;
						duan=1;
					}
					else if(cun[j]==pos){
						if(duan){
							cnt++;
						}
						else{
							if(l<n){
								cnt++;
							}
							else{
								break;
							}
						}
					}	
					else{
						if(duan){
							cnt++;
						}
						else{
							break;
						}
					}
				} 
				else{
					cnt++;
				}
			} 
		}
//		printf("%d %d\n",zong,cnt);
		if(cnt==k){
			flagg=1;
			for(int i=1;i<=zong;i++){
				ans[i]=cun[i];
			}
		}
		return ;
	}
	if(x>=l&&x<=r){
		dfs(x+1,l,r,zong);
	}
	else{
		cun[x]=0;
		dfs(x+1,l,r,zong);
		cun[x]=1;
		dfs(x+1,l,r,zong);
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	scanf("%d %d",&c,&t);
	while(t--){
		scanf("%d %d",&n,&k);
		bool flag1=1;
		cin>>s;
		s=" "+s;
		for(int i=1;i<=n;i++){
			int x=s[i]-'0';
			if(x){
				flag1=0;
			}
		}
		if(n==1&&s[1]=='0'){
//			printf("1\n");
			printf("Impossible\n");
			continue;
		}
		if(flag1){
			solve1();
			continue;
		}
		if(n<=15&&k<=200){
			long long chu=(n+2)*(n-1)/2;
			if(k<chu){
				printf("Impossible\n");
				continue;
			}
			if(k==chu){
				for(int i=1;i<=n;i++){
					cout<<s[i];
				}
				printf("\n");
				continue;
			}
			bool pan=0;
			for(int i=n+1;i<=15;i++){
				if(pan){
					break;
				}
				for(int j=1;j+n-1<=i;j++){
					flagg=0;
					for(int ss=1;ss<=n;ss++){
						cun[j+ss-1]=(int)(s[ss]-'0');
					}
					dfs(1,j,j+n-1,i);
					if(flagg){
						for(int k=1;k<=i;k++){
							printf("%d",ans[k]);
						}
						printf("\n");
						pan=1;
						break;
					}
				}
			}
			if(!pan){
				printf("Impossible\n");
			}
		}
		else{
			printf("Impossible\n");
		}
	}
	return 0;
}
