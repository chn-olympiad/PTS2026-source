#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;
#define debug(x) cerr<<"#"<<__LINE__<<": "<<#x<<" = "<<(x)<<"\n"
const int _MAXn=5010;

int n,m;
int tmp,sum;
void Solve(){
	sum=0;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d",&tmp);
		sum^=tmp;
	}
	for(int i=1;i<=m;i++)scanf("%d",&tmp);
	if(m!=1){
		printf("No\n");
		return;
	}
	if(tmp==sum){
		printf("Yes\n");
		for(int i=1;i<n;i++)printf("1 ");
		printf("\n");
	}else printf("No\n");
} 

int caseid;
int T;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&caseid,&T);
	while(T--){
		Solve();
	}
}
