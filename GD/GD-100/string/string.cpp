#include<bits/stdc++.h>
#define int long long
#define MAXN 205
using namespace std;
int c,T,n,k,cnt,b[MAXN],m,flag;
char ts[MAXN];
string s;
void f(int x){
	if(x==m+1){
		bool ff=0;cnt=0;
		for(int i=1;i<=m;i++){
			for(int j=i;j<=m;j++){
				string st="";
				for(int k=i;k<=j;k++){
					char cc=b[k]+'0';
					st+=cc;
				}
				//cout<<st<<"\n";
				if(st==s)ff=1;
				if(st<s)cnt++;
			}
		}
		//for(int i=1;i<=m;i++)cout<<b[i];
		//cout<<"!!!!!\n"<<cnt<<' '<<ff<<"\n";
		if(cnt==k&&ff){
			flag=1;
		}
		return;
	}
	if(flag)return;
	b[x]=0;
	f(x+1);
	if(flag)return;
	b[x]=1;
	f(x+1);
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--){
		scanf("%lld%lld",&n,&k);flag=0;
		scanf("%s",ts+1);s="";
		for(int i=1;i<=n;i++){
			s+=ts[i];
		}
		for(int i=1;i<=15;i++){
			m=i;
			f(1);
			if(flag){
				for(int j=1;j<=m;j++){
					printf("%lld",b[j]);
				}
				printf("\n");
				break;
			}
		}
		if(!flag)printf("Impossible\n"); 
	}
	return 0;
}

