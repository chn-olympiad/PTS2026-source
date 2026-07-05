#include<bits/stdc++.h>
using namespace std;
const long long N=998244353;
struct tree{
	long long fa=0,son=0;
	long long gai[2];
	double jie[100005];
	bool may[100005];
	int smay[100005];
}t[5005];

int add(int j,int c,int m){
	t[j].jie[m]=t[t[j].fa].jie[m]*t[j].gai[1]/t[j].gai[2];
	t[j].jie[m+c]=t[t[j].fa].jie[m]*(t[j].gai[2]-t[j].gai[1])/t[j].gai[2];
	t[j].smay[m]=t[t[j].fa].smay[m];
	t[j].smay[m+c]=t[t[j].fa].smay[m]+1;
	return 0;
}
int wisher(int j){
	int m=0;
	if(j==1){
		return 0;
	}else{
		int c=sizeof(t[t[j].fa].may);
		while(t[t[j].fa].may[m]){
			add(j,c,m);
		}
	}
	return 0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	long long C,T;
	cin>>C>>T;
	while(T--){
		memset(t,0,sizeof(t));
		int n;
		cin>>n;
		for(int i=1;i<=n;i++){
			int u,v;
			cin>>u>>v;
			t[u].son++;
			t[v].fa=u;
		}
		for(int i=2;i<=n;i++){
			t[i].gai[1]=t[i].son;
			t[i].gai[2]=t[t[i].fa].son;
		}
	}
}