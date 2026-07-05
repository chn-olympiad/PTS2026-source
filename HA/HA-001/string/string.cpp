#include<bits/stdc++.h>
using namespace std;
const int N=2e2+10;
long long c,t,n,k,res;
bool b[N],flag,cnt[N];
string s,ans,cntt;
void dfs(int x,string y){
	int cnt=0;
	bool flag=false;
	for(int l=0;l<x;l++){
		for(int r=l;r<x;r++){
			cntt="";
			for(int k=l;k<=r;k++){
				cntt+=y[k];
			}
			if(cntt<s){
				cnt++;
			}
			if(cntt==s){
				flag=true;
			}
		}
	}
	if(flag&&cnt==k){
		ans=y;
		return;
	}
	if((ans!=""&&x>=ans.size())||x>=15){
		return;
	}
	dfs(x+1,y+'0');
	dfs(x+1,y+'1');
}
void dfs1(int x,int y,int z){
	if(y%(n-1)==0){
		if(z+y/(n-1)<res){
			res=z+y/(n-1);
			for(int i=1;i<n;i++){
				cnt[i]=b[i];
			}
		}
		flag=true;
	}
	if(!x){
		return;
	}
	if(y>=x*(x+1)/2){
		b[x]=true;
		dfs1(x-1,y-x*(x+1)/2,z+x+1);
		b[x]=false;
	}
	dfs1(x-1,y,z);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld%lld",&n,&k);
		cin>>s;
		if(4<=c&&c<=6){
			if(n*(n+1)/2-1>k){
				printf("Impossible\n");
			}else{
				memset(b,false,sizeof b);
				k-=n*(n+1)/2-1;
				flag=false;
				res=1e18;
				dfs1(n-1,k,0);
				if(!flag){
					printf("Impossible\n");
				}else{
					cout<<s;
					for(int i=1;i<n;i++){
						if(cnt[i]){
							k-=i*(i+1)/2;
						}
					}
					for(int i=1;i<=k/(n-1);i++){
						printf("0");
					}
					for(int i=1;i<n;i++){
						if(cnt[i]){
							printf("1");
							for(int j=1;j<=i;j++){
								printf("0");
							}
						}
					}
					printf("\n");
				}
			}
			continue;
		}
		ans="";
		dfs(0,"");
		if(ans==""){
			ans="Impossible";
		}
		cout<<ans<<endl;
	}
	return 0;
}
